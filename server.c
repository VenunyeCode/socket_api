#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <arpa/inet.h>
#include <poll.h>

#define BUFFER_SIZE 1024

/* ===== Structure client (Req1.8) ===== */
typedef struct Client {
    int fd;
    struct sockaddr_in addr;
    char buffer[BUFFER_SIZE];
    int buffer_len;

    char role[10];          // "OWNER", "TENANT" ou ""
    int attempts;           // tentatives pour le locataire

    struct Client *next;
} Client;

/* Etat global du système  */
typedef struct {
    char code[7];           // code à 6 chiffres
    char owner_password[64];
    int owner_fd;
    time_t rental_end;
    FILE *history;
} System;

void generate_code(System *sys) {
    for (int i = 0; i < 6; i++) {
        sys->code[i] = '0' + rand() % 10;
    }
    sys->code[6] = '\0';
    printf("[SYSTEM] Nouveau code : %s\n", sys->code);
}

void send_msg(int fd, const char *msg) {
    write(fd, msg, strlen(msg));
}

Client *add_client(Client **list, int fd, struct sockaddr_in *addr) {
    Client *c = malloc(sizeof(Client));
    c->fd = fd;
    c->addr = *addr;
    c->buffer_len = 0;
    c->attempts = 0;
    strcpy(c->role, "");
    c->next = *list;
    *list = c;

    printf("[CONNEXION] Client connecté fd=%d\n", fd);
    return c;
}

void remove_client(Client **list, int fd, System *sys) {
    Client *prev = NULL;
    Client *cur = *list;

    while (cur) {
        if (cur->fd == fd) {

            if (fd == sys->owner_fd) {
                sys->owner_fd = -1;
                printf("[INFO] Propriétaire déconnecté\n");
            }

            if (prev)
                prev->next = cur->next;
            else
                *list = cur->next;

            close(cur->fd);
            free(cur);
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

/*  Traitement des commandes  */
void process_command(Client *client, char *cmd, System *sys) {
    char msg[256];

    /* ROLE OWNER <password> */
    if (strncmp(cmd, "ROLE OWNER ", 11) == 0) {
        char password[64];
        char pseudo[64];
        sscanf(cmd + 11, "%63s %63s", pseudo, password);

        if (strcmp(password, sys->owner_password) != 0) {
            send_msg(client->fd, "ERR Mauvais mot de passe\n");
            return;
        }

        strcpy(client->role, "OWNER");
        sys->owner_fd = client->fd;
        generate_code(sys);

        sprintf(msg, "OK OWNER\nCODE %s\n", sys->code);
        send_msg(client->fd, msg);
        return;
    }

    /* ROLE TENANT */
    if (strcmp(cmd, "ROLE TENANT") == 0) {
        strcpy(client->role, "TENANT");
        client->attempts = 0;
        send_msg(client->fd, "OK TENANT\n");
        return;
    }

    /* SETCODE */
    if (strncmp(cmd, "SETCODE ", 8) == 0) {
        if (strcmp(client->role, "OWNER") != 0) {
            send_msg(client->fd, "ERR Vous n'êtes pas propriétaire\n");
            return;
        }

        char new_code[16];
        sscanf(cmd + 8, "%15s", new_code);

        if (strlen(new_code) != 6) {
            send_msg(client->fd, "ERR Code invalide\n");
            return;
        }

        strcpy(sys->code, new_code);
        send_msg(client->fd, "OK Code modifié\n");
        return;
    }

    /* SETDURATION */
    if (strncmp(cmd, "SETDURATION ", 12) == 0) {
        if (strcmp(client->role, "OWNER") != 0) {
            send_msg(client->fd, "ERR Vous n'êtes pas propriétaire\n");
            return;
        }

        int seconds = atoi(cmd + 12);
        sys->rental_end = time(NULL) + seconds;
        send_msg(client->fd, "OK Durée définie\n");
        return;
    }

    /* TRY <code> */
    if (strncmp(cmd, "TRY ", 4) == 0) {
        if (strcmp(client->role, "TENANT") != 0) {
            send_msg(client->fd, "ERR Vous n'êtes pas locataire\n");
            return;
        }

        char code_try[16];
        sscanf(cmd + 4, "%15s", code_try);

        fprintf(sys->history, "TRY %s\n", code_try);
        fflush(sys->history);

        if (strcmp(code_try, sys->code) == 0) {
            send_msg(client->fd, "OK Accès autorisé\n");
            client->attempts = 0;
            return;
        }

        client->attempts++;

        if (client->attempts >= 3) {
            send_msg(client->fd, "ERR Alarme déclenchée\n");

            if (sys->owner_fd != -1)
                send_msg(sys->owner_fd, "ALERT 3 tentatives échouées\n");

            generate_code(sys);

            if (sys->owner_fd != -1) {
                sprintf(msg, "CODE %s\n", sys->code);
                send_msg(sys->owner_fd, msg);
            }

            client->attempts = 0;
        } else {
            send_msg(client->fd, "ERR Code incorrect\n");
        }
        return;
    }

    /* Req1.6 : serveur répétitif */
    send_msg(client->fd, cmd);
    send_msg(client->fd, "\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <port>\n", argv[0]);
        return 1;
    }

    srand(time(NULL));

    System sys;
    sys.owner_fd = -1;
    sys.rental_end = 0;

    sys.history = fopen("history.log", "a");

    FILE *f = fopen("owner_code.txt", "r"); 
    fgets(sys.owner_password, 64, f);
    sys.owner_password[strcspn(sys.owner_password, "\n")] = '\0';
    fclose(f);

    generate_code(&sys);

    int server_sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(atoi(argv[1]));
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_sock, (struct sockaddr *)&addr, sizeof(addr));
    listen(server_sock, 10);

    Client *clients = NULL;

    while (1) {
        int count = 1;
        for (Client *c = clients; c; c = c->next) count++;

        struct pollfd fds[count];
        fds[0].fd = server_sock;
        fds[0].events = POLLIN;

        int i = 1;
        for (Client *c = clients; c; c = c->next) {
            fds[i].fd = c->fd;
            fds[i].events = POLLIN;
            i++;
        }

        poll(fds, count, 1000);

        if (fds[0].revents & POLLIN) {
            struct sockaddr_in caddr;
            socklen_t len = sizeof(caddr);
            int cfd = accept(server_sock, (struct sockaddr *)&caddr, &len);
            add_client(&clients, cfd, &caddr);
            send_msg(cfd, "OK Connected\n");
        }

        i = 1;
        for (Client *c = clients; c; c = c->next, i++) {
            if (fds[i].revents & POLLIN) {
                int n = read(c->fd, c->buffer, BUFFER_SIZE - 1);
                if (n <= 0) {
                    remove_client(&clients, c->fd, &sys);
                    break;
                }

                c->buffer[n] = '\0';

                if (strcmp(c->buffer, "/quit\n") == 0) {
                    remove_client(&clients, c->fd, &sys);
                    break;
                }

                c->buffer[strcspn(c->buffer, "\n")] = '\0';
                process_command(c, c->buffer, &sys);
            }
        }

        if (sys.rental_end > 0 && time(NULL) >= sys.rental_end) {
            generate_code(&sys);
            if (sys.owner_fd != -1) {
                char msg[64];
                sprintf(msg, "CODE %s\n", sys.code);
                send_msg(sys.owner_fd, msg);
            }
            sys.rental_end = 0;
        }
    }
}
