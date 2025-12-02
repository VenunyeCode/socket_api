
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <poll.h>

#define MSG_LEN 1024
#define MAX_CLIENTS 100

typedef struct client_s {
	int fd;
	struct sockaddr_in addr;
	struct client_s *next;
} client_t;

client_t *clients = NULL;

void add_client(int fd, struct sockaddr_in *addr) {
	client_t *c = malloc(sizeof(client_t));
	c->fd = fd;
	c->addr = *addr;
	c->next = clients;
	clients = c;
}

void remove_client(int fd) {
	client_t **p = &clients;
	while(*p) {
		if ((*p)->fd == fd) {
			client_t *tmp = *p;
			*p = (*p)->next;
			close(tmp->fd);
			free(tmp);

			return; 
		}
		p = &((*p)->next);
	}
}

client_t *find_client(int fd) {
	client_t *c = clients;

	while(c) {
		if (c->fd == fd) return c;
		c = c->next;
	}

	return NULL;
}

int main(int argc , char *argv[])
{
	if (argc != 2) {
		fprintf(stderr, "Usage %s <server_port>\n", argv[0]);
		exit(1);
	}

	int server_port = atoi(argv[1]);
	int server_fd = socket(AF_INET, SOCK_STREAM, 0);

	if(server_fd < 0) {
		perror("socket");
		exit(1);
	}

	struct sockaddr_in server;
	memset(&server, 0, sizeof(server));
	server.sin_family = AF_INET;
	server.sin_addr.s_addr = htonl(INADDR_ANY);
	server.sin_port = htons(server_port);

	if(bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
		perror("bind");
		exit(1);
	}

	if (listen(server_fd, 10) < 0) {
        perror("listen"); 
		exit(1);
    }

	printf("Server running on port %d\n", server_port);

	while(1) {
		struct pollfd fds[MAX_CLIENTS + 1];
		int nfds = 0;
		fds[nfds].fd = server_fd;
		fds[nfds].events = POLLIN;
		nfds++;

		//let's add clients
		client_t *c = clients;
		while(c) {
			fds[nfds].fd = c->fd;
			fds[nfds].events = POLLIN;
			nfds++;
			c = c->next;
		}
		// let's wait for activity

		int activity = poll(fds, nfds, -1);
		if(activity < 0) {
			perror("poll");
			continue;
		}

		// is there a new connexion ?
		if (fds[0].revents & POLLIN) {
			struct sockaddr_in cli_addr; // new client address;
			socklen_t cli_len = sizeof(cli_addr);
			int new_fd = accept(server_fd, (struct sockaddr *)&cli_addr, &cli_len);

			if(new_fd > 0) {
				printf("New client %s:%d\n",
					inet_ntoa(cli_addr.sin_addr), 
					ntohs(cli_addr.sin_port));
				
				add_client(new_fd, &cli_addr);
			}
		}

		// clients messages
		for(int i = 1; i<nfds; i++) {
			if (fds[i].revents && POLLIN) {
				int fd = fds[i].fd;
				char buff[MSG_LEN];
				int n = recv(fd, buff, MSG_LEN-1, 0);

				if(n <= 0) {
					printf("Client disconnected\n");
					remove_client(fd);
				} else {
					buff[n] = '\0';

					// if /quit -> close 
					if(strncmp(buff, "/quit", 5) == 0) {
						// find client port and ip in order to display which client closed the connection.
						client_t *cli = find_client(fd);

						if(cli) {
							 printf("Client %s:%d requested to quit\n",
								inet_ntoa(cli->addr.sin_addr),
								ntohs(cli->addr.sin_port));
						}
						remove_client(fd);
					} else {
						// echo
						send(fd, buff, n, 0);
					}
				}
			}
		}
	}

	close(server_fd);
	return 0;
}