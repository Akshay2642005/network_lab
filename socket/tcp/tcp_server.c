#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

int main() {
  int sockfd, newsock;
  struct sockaddr_in server, client;
  socklen_t len = sizeof(client);
  char buffer[1024];
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(8080);
  if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }
  if (listen(sockfd, 5) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }
  newsock = accept(sockfd, (struct sockaddr*)&client, &len);
  read(newsock, buffer, sizeof(buffer));
  printf("Message: %s\n", buffer);
  send(newsock, "Hello from server!", 18, 0);
  close(newsock);
  close(sockfd);
  return 0;
}
