
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>		//socket
#include <arpa/inet.h>		//inet_addr
#include <unistd.h>
#include <poll.h>

#define MSG_LEN 1024

int main(int argc , char *argv[])
{
	if (argc != 3) {
        printf("Usage: %s <server_ip> <port>\n", argv[0]);
        exit(1);
    }

	const char *ip = argv[1];
	int port = atoi(argv[2]);

	int sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock < 0) {
		perror("socket");
		exit(1);
	}

	struct sockaddr_in serv;
	memset(&serv, 0, sizeof(serv));

	serv.sin_family = AF_INET;
	serv.sin_port = htons(port);
	inet_aton(ip, &serv.sin_addr);

	if (connect(sock, (struct sockaddr *)&serv, sizeof(serv)) < 0) {
        perror("connect");
        exit(1);
    }

	printf("Connected to %s:%d\n", ip, port);
	while(1) {
		struct pollfd fds[2];

		//keyboard
		fds[0].fd = STDIN_FILENO;
		fds[0].events = POLLIN;

		//network socket
		fds[1].fd = sock;
		fds[1].events = POLLIN;

		poll(fds, 2, -1);

		//keyboard message
		if(fds[0].revents && POLLIN) {
			char buff[MSG_LEN];
			fgets(buff, MSG_LEN, stdin);

			send(sock, buff, strlen(buff), 0);

			if (strncmp(buff, "/quit", 5) == 0) {
                printf("Closing...\n");
                break;
            }
		}

		// server message
        if (fds[1].revents & POLLIN) {
            char buff[MSG_LEN];
            int n = recv(sock, buff, MSG_LEN-1, 0);

            if (n <= 0) {
                printf("Server closed connection.\n");
                break;
            }

            buff[n] = '\0';
            printf("Server> %s", buff);
        }
	}

	close(sock);
	return 0;

}