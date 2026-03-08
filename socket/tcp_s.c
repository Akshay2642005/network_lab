#include <WinSock2.h>
#include <WS2tcpip.h>
#include <rpcndr.h>
#include <stdio.h>
#include <winsock2.h>

int main () {
  WSADATA wsa;
  SOCKET server_socket, client_socket;
  struct sockaddr_in server, client;
  int c = sizeof(struct sockaddr_in);
  char buffer[512] = {0};

  WSAStartup(MAKEWORD(2,2), &wsa);

  server_socket = socket(AF_INET, SOCK_STREAM, 0);

  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(8080);

  boolean err = bind(server_socket, (struct sockaddr *)&server, sizeof(server));
  listen(server_socket,3);

  printf("Server: Waiting for connections on port 8080...\n");

  client_socket = accept(server_socket, (struct sockaddr*)&client, &c);
  printf("Server: Connection accepted!\n");

  recv(client_socket, buffer, 512, 0);
  printf("Client says: %s\n", buffer);

  char *message = "Hello From Server!";
  send(client_socket, message, strlen(message), 0);

  closesocket(client_socket);
  closesocket(server_socket);

  return 0;
}
