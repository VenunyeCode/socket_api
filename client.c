
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>		//socket
#include <arpa/inet.h>		//inet_addr
#include <unistd.h>
#define MSG_LEN 1024


int main(int argc , char *argv[])
{
	int sock;
	int n;
	struct sockaddr_in adresse;
	char buff[MSG_LEN];

	if(argc != 3) {
		fprintf(stderr, "Usage: %s <server_ip> <server_port>\n", argv[0]);
	}

	const char *server_ip = argv[1];
	int server_port = atoi(argv[2]);
	
	//Create socket //////////////////////////////////////////////////////
	sock = socket(AF_INET , SOCK_STREAM , 0);
	if (sock == -1)
	{
		printf("Could not create socket");
	}
	puts("Socket created");
	
	
	memset(&adresse, 0, sizeof(adresse));
	adresse.sin_family = AF_INET;
	adresse.sin_port = htons(server_port);

	if(inet_aton(server_ip, &adresse.sin_addr) == 0) {
		fprintf(stderr, "Invalid IP address: %s\n", server_ip);
		close(sock);
		return 1;
	}

	//Connect to remote server //////////////////////////////////////////////////////
	if (connect(sock , (struct sockaddr *)&adresse , sizeof(adresse)) < 0)
	{
		perror("connect failed. Error");
		return 1;
	}
	puts("Connected\n");
	
	
	while (1) {
		printf("> ");
		fflush(stdout);

		if(fgets(buff, MSG_LEN, stdin) == NULL) {
			break;
		}

		n = send(sock, buff, strlen(buff), 0);
		if(n < 0) {
			perror("Send failed");
			break;
		}

		if(strncmp(buff, "/quit", 5) == 0) {
			printf("Closing connection... \n");
			break;
		}

		n = recv(sock, buff, MSG_LEN - 1, 0);
		if (n <= 0) {
			if (n < 0) perror("recv failed");
			else printf("Server closed connection.\n");
			break;
		}

		buff[n] = '\0';
		printf("Server: %s", buff);
	}
	close(sock);
	return 0;
}