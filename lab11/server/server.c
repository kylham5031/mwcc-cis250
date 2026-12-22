#include <arpa/inet.h>   // sockaddr_in, INADDR_ANY, htons
#include <netinet/in.h>  // Internet address structures 
#include <stdio.h>       // printf, perror
#include <stdlib.h>      // exit
#include <string.h>      // strlen
#include <sys/socket.h>  // socket functions
#include <unistd.h>      // close

#define PORT 9090

int main()
{

  int server_fd, new_socket;

  // Create the socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);

  if (server_fd < 0)
  {
    perror("Socket creation failed!");
    exit(1);
  }

  // Bind socket to address and port
  struct sockaddr_in address;


  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
  {
    perror("Bind failed!");
    exit(1);
  }


  // Listen for connections
  if (listen(server_fd, 3) < 0)
  {
    perror("Listen failed!");
    exit(1);
  }

  // Accept connections
  while(1)
  {
    int addrlen = sizeof(address); 

    new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);

    if (new_socket < 0)
    {
      perror("Accept failed!");
      exit(1);
    }

    printf("Client connected!\n");
  

  // Read data
  while(1)
  {
    char buffer[1024] = {0};

    int bytes_received = recv(new_socket, buffer, sizeof(buffer) - 1, 0);

    if (bytes_received < 0)
    {
      perror("Receive failed!");
      break;
    }

    if (bytes_received == 0)
    {
      break;
    }
    
    printf("Received: %s\n", buffer);
  
    // Echo the received message
    int bytes_sent = 0;

    while (bytes_sent < bytes_received)
    {
      int result = send(new_socket, &buffer[bytes_sent], bytes_received - bytes_sent, 0);

      if (result < 0)
      {
        perror("Send failed!");
        break;
      }

      if (result == 0)
      {
        break;
      }

      bytes_sent += result;
    }

    if (bytes_sent < bytes_received)
    {
      break;
    }
  }

    // Close client socket
    if (close(new_socket) < 0)
    {
      perror("Close failed!");
    }
}

  // Cleanup
  if (close(server_fd) < 0)
  {
    perror("Close failed!");
    exit(1);
  }

    return 0;
}
