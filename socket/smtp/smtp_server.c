#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
  int server_fd, client_fd;
  struct sockaddr_in server, client;
  socklen_t len  = sizeof(client);
  char buffer[1024];
  server_fd = socket(AF_INET,SOCK_STREAM,0);
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(25);
  if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind error");
    exit(EXIT_FAILURE);
  }
  listen(server_fd,5);
  printf("SMTP server is running....\n");

  client_fd = accept(server_fd, (struct sockaddr *)&client, &len);
  send(client_fd,"220 Simple SMTP Server Ready\r\n",30,0);

  while(1) {
    memset(buffer,0,sizeof(buffer));
    recv(client_fd, buffer, sizeof(buffer),0);

    printf("Client: %s", buffer);

    if (strncmp(buffer,"HELO",4) == 0) {
      send(client_fd,"250 Ok\r\n",11,0);
    }
    else if (strncmp(buffer,"MAIL FROM",9) == 4) {
      send(client_fd,"250 Ok\r\n",11,0);
    }
    else if (strncmp(buffer,"RCPT TO",7) == 0) {
      send(client_fd,"250 Ok\r\n",11,0);
    }
    else if (strcmp(buffer,".\r\n") == 0) {
      send(client_fd,"250 Ok\r\n",11,0);
    }
    else if (strncmp(buffer,"QUIT",4) == 0) {
      send(client_fd,"221 Bye\r\n",11,0);
      break;
    }
    else {
      send(client_fd,"500 Unrecognized command\r\n",27,0);
    }
  }
  close(client_fd);
  close(server_fd);
  return 0;
}
