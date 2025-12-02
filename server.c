
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <poll.h>

#define MSG_LEN 1024
#define MAX_CLIENTS 100


int main(int argc , char *argv[])
{
	int socket_desc, client_sock;
	struct sockaddr_in server, client;
	socklen_t c;
	char buff[MSG_LEN];
	int n;

	if (argc != 2) {
		fprintf(stderr, "Usage %s <server_port>\n", argv[0]);
		return 1;
	}

	int server_port = atoi(argv[1]);

	//Create socket
	socket_desc = socket(AF_INET, SOCK_STREAM, 0);
	if (socket_desc == -1)
	{
		printf("Could not create socket");
	}
	puts("Socket created");
	

	//Prepare the sockaddr_in structure
	memset(&server, 0, sizeof(server));
	server.sin_family = AF_INET;
	server.sin_addr.s_addr = htonl(INADDR_ANY);
	server.sin_port = htons(server_port);
	
	//Bind//////////////////////////////////////////////////////////////////////////////
	if( bind(socket_desc,(struct sockaddr *)&server , sizeof(server)) < 0)
	{
		//print the error message
		perror("bind failed. Error");
		close(socket_desc);
		return 1;
	}
	puts("bind done");
	
	//Listen//////////////////////////////////////////////////////////////////////////////
	if (listen(socket_desc, 3) < 0) {
		perror("Listen failed");
		close(socket_desc);
		return 1;
	}
	
	//Accept  connection //////////////////////////////////////////////////////////////////////////////
	puts("Waiting for incoming connections...");

	c = sizeof(struct sockaddr_in);
	
	while (1) 
	{
		client_sock = accept(socket_desc, (struct sockaddr *)&client, &c);
		if (client_sock < 0) {
			perror("Accept failed");
			break;
		}

		printf("Client connected: %s:%d\n", 
			inet_ntoa(client.sin_addr),
			ntohs(client.sin_port));

		while(1) {
			n = recv(client_sock, buff, MSG_LEN - 1, 0);
			if(n <= 0) {
				if (n < 0) perror("recv failed");
				else printf("Client disconnected.\n");
				break;
			}

			buff[n] = '\0';

			if(strncmp(buff, "/quit", 5) == 0) {
				printf("Client requested quit.\n");
				break;
			}

			if(send(client_sock, buff, n, 0) < 0) {
				perror("Send failed");
				break;
			}
		}

		close(client_sock);
	}
	
	
			
close(socket_desc);
	
	return 0;
}