#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <ip> <port>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Erreur création socket\n");
        return 1;
    }

    struct sockaddr_in serveur;
    serveur.sin_family = AF_INET;
    serveur.sin_port = htons(atoi(argv[2]));
    inet_pton(AF_INET, argv[1], &serveur.sin_addr);

    if (connect(sock, (struct sockaddr *)&serveur, sizeof(serveur)) < 0) {
        printf("Erreur connexion\n");
        return 1;
    }

    char buffer[1024];

    printf("=== Connecté au serveur ===\n");

    /* 🔽 CORRECTION DU DÉCALAGE 🔽 */
    int n = read(sock, buffer, sizeof(buffer) - 1);
    if (n > 0) {
        buffer[n] = '\0';
        printf("Serveur: %s", buffer);
    }

    printf("\nCommandes disponibles:\n");
    printf("  ROLE OWNER <pseudo> <secret>  - Se connecter en tant que propriétaire\n");
    printf("  ROLE TENANT                   - Se connecter en tant que locataire\n");
    printf("  SETCODE <123456>              - Changer le code (propriétaire)\n");
    printf("  SETDURATION <secondes>        - Définir durée location (propriétaire)\n");
    printf("  TRY <123456>                  - Essayer un code (locataire)\n");
    printf("  /quit                         - Quitter\n\n");

    while (1) {
        printf("> ");

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            break;
        }

        write(sock, buffer, strlen(buffer));

        if (strcmp(buffer, "/quit\n") == 0) {
            printf("Au revoir!\n");
            break;
        }

        n = read(sock, buffer, sizeof(buffer) - 1);
        if (n <= 0) {
            printf("Serveur déconnecté\n");
            break;
        }

        buffer[n] = '\0';
        printf("Serveur: %s\n", buffer);
    }

    close(sock);
    return 0;
}
