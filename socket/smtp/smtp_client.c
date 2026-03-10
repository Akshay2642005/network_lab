#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>


int main() {
  int sockfd;
  struct sockaddr_in server;
  char buffer[1024];
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr("127.0.0.1");
  server.sin_port = htons(8080);
  int _ = connect(sockfd, (struct sockaddr* )&server, sizeof(server));
  recv(sockfd,buffer,sizeof(buffer),0);
  printf("Server: %s\n",buffer);

  char *helo = "HELO localhost";
  send(sockfd,helo, strlen(helo),0);
  recv(sockfd,buffer,sizeof(buffer),0);
  printf("%s\n",buffer);

  char *mailfrom = "MAIL FROM: <a@test.com>";
  send(sockfd,mailfrom, strlen(mailfrom),0);
  recv(sockfd,buffer,sizeof(buffer),0);
  printf("%s\n",buffer);

  char *rcptto = "RCPT TO: <b@test.com>";
  send(sockfd,rcptto, strlen(rcptto),0);
  recv(sockfd,buffer,sizeof(buffer),0);
  printf("%s\n",buffer);

  char *data = "DATA\r\n";
  send(sockfd, data, strlen(data), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s\n", buffer);

  char *email_content = "Subject: Test Email\r\n\r\nThis is a test email.\r\n.\r\n";
  send(sockfd, email_content, strlen(email_content), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s\n", buffer);

  char *quit = "QUIT";
  send(sockfd, quit, strlen(quit), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s\n", buffer);

  close(sockfd);
  return 0;
}
