#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
  int sockfd;
  struct sockaddr_in server_addr;
  char buffer[1024] = "Hello, Server!";
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  server_addr.sin_port = htons(8080);
  if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect error");
    exit(EXIT_FAILURE);
  }
  send(sockfd,buffer, sizeof(buffer),0);
  printf("Message sent to server: %s\n", buffer);
  read(sockfd, buffer, sizeof(buffer));
  printf("Message received from server: %s\n", buffer);
  close(sockfd);
}
