#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
  int sockfd;
  struct sockaddr_in server_addr;
  char buffer[1024] = "Hello Server!";
  char response[1204];
  socklen_t addr_len = sizeof(server_addr);
  sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  sendto(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr*)&server_addr, addr_len);
  printf("Message sent to server: %s\n", buffer);
  recvfrom(sockfd, response, sizeof(response), 0, (struct sockaddr *)&server_addr, &addr_len);
  printf("Response from server: %s\n", response);
  closefrom(sockfd);
  return 0;
}
