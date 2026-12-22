#include <arpa/inet.h>  // htons, inet_pton
#include <netinet/in.h> // Internet address  structures
#include <stdio.h>      // printf, perror, fgets
#include <stdlib.h>     // exit 
#include <string.h>       // strlen
#include <sys/socket.h> // Socket functions
#include <unistd.h>     // close


#define IP_ADDR "127.0.0.1"
#define PORT 9090


int main()
{
  // Create the socket
  int sock = 0; 

  sock = socket(AF_INET, SOCK_STREAM, 0);

  if (sock < 0)
  {
    perror("Socket creation failed");
    exit(1);
  }

  // Connect to the server
  struct sockaddr_in server_addr;

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);

  if (inet_pton(AF_INET, IP_ADDR, &server_addr.sin_addr) <= 0)
  {
    perror("Invalid Address!");
    exit(1);
  }

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
  {
    perror("Connection failed!");
    exit(1);
  }

  while(1)
  {
    char message[1024] = {0};

    printf("Enter Message: ");

    if (fgets(message, sizeof(message), stdin) == NULL)
    {
      break;
    }


    // Quit when user enters quit 
    if (strcmp(message, "quit\n") == 0 || strcmp(message, "quit") == 0)
    {
      break;
    }

    int length = strlen(message);
    int bytes_sent = 0; 
    
    while (bytes_sent < length)
    {
      int result = send(sock, &message[bytes_sent], length - bytes_sent, 0);

      if (result < 0)
      {
        perror("Send failed!");
        exit(1);
      }

      if (result == 0)
      {
        exit(1);
      }

      bytes_sent += result;
    }

    // Recieve the server response
    char buffer[1024] = {0};
    int bytes_received = 0;

    while (bytes_received < length)
    {
      int result = recv(sock, &buffer[bytes_received], length - bytes_received, 0);

      if (result < 0)
      {
        perror("Receive failed!");
        exit(1);
      }

      if (result == 0)
      {
        printf("Server disconnected!\n");
        exit(1);
      }

      bytes_received += result;
    }

    printf("Received: %s\n", buffer);
  }

  // Cleanup
  if (close(sock) < 0)
  {
    perror("Close failed!");
    exit(1);
  }

  return 0;
}
