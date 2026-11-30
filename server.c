
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib, "Ws2_32.lib")

#define PORT 54000
#define BUFFER_SIZE 1024

int main(void)
{
    int i;
    const char* response;

    WSADATA wsa;
    SOCKET server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    int client_size;

    char buffer[BUFFER_SIZE];
    int bytes_received;

    SOCKET udp_socket;
    struct sockaddr_in udp_client_address;
    int udp_client_size;
    int udp_bytes;
    char udp_buffer[BUFFER_SIZE];

    const char* udp_response = "UDP communication is working!";

    printf("====================================\n");
    printf("     TCP NETWORK MONITOR SERVER\n");
    printf("====================================\n");

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        printf("Winsock initialization failed.\n");
        return 1;
    }

    // Create TCP socket
    server_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (server_socket == INVALID_SOCKET)
    {
        printf("TCP socket creation failed.\n");
        WSACleanup();
        return 1;
    }

    // Configure server address
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    server_address.sin_port = htons(PORT);

    // Bind TCP socket
    if (bind(server_socket, (struct sockaddr*)&server_address,
        sizeof(server_address)) == SOCKET_ERROR)
    {
        printf("TCP bind failed. Error: %d\n", WSAGetLastError());
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    // Listen for TCP connections
    if (listen(server_socket, 5) == SOCKET_ERROR)
    {
        printf("Listen failed.\n");
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    printf("Server started successfully!\n");
    printf("Waiting for client on port %d...\n", PORT);

    // Accept client connection
    client_size = sizeof(client_address);

    client_socket = accept(server_socket,
        (struct sockaddr*)&client_address, &client_size);

    if (client_socket == INVALID_SOCKET)
    {
        printf("Client connection failed. Error: %d\n",
            WSAGetLastError());

        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    printf("\nClient connected successfully!\n");

    // Receive five TCP messages
    for (i = 0; i < 5; i++)
    {
        bytes_received = recv(client_socket, buffer,
            BUFFER_SIZE - 1, 0);

        if (bytes_received <= 0)
        {
            printf("Client disconnected or receive failed.\n");
            break;
        }

        buffer[bytes_received] = '\0';

        printf("TCP Test %d: %s\n", i + 1, buffer);

        // Send TCP response
        response = "TCP connection is working!";

        if (send(client_socket, response,
            (int)strlen(response), 0) == SOCKET_ERROR)
        {
            printf("TCP response failed.\n");
            break;
        }

        printf("TCP response %d sent.\n", i + 1);
    }

    // Close TCP sockets
    closesocket(client_socket);
    closesocket(server_socket);

    printf("\nTCP communication completed.\n");

    // Create UDP socket
    udp_socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    if (udp_socket == INVALID_SOCKET)
    {
        printf("UDP socket creation failed.\n");
        WSACleanup();
        return 1;
    }

    // Configure UDP server port
    server_address.sin_port = htons(54001);

    // Bind UDP socket
    if (bind(udp_socket, (struct sockaddr*)&server_address,
        sizeof(server_address)) == SOCKET_ERROR)
    {
        printf("UDP bind failed. Error: %d\n", WSAGetLastError());
        closesocket(udp_socket);
        WSACleanup();
        return 1;
    }

    printf("\nUDP server started on port 54001.\n");
    printf("Waiting for UDP message...\n");

    // Receive UDP message
    udp_client_size = sizeof(udp_client_address);

    udp_bytes = recvfrom(udp_socket, udp_buffer,
        BUFFER_SIZE - 1, 0,
        (struct sockaddr*)&udp_client_address,
        &udp_client_size);

    if (udp_bytes >= 0)
    {
        udp_buffer[udp_bytes] = '\0';

        printf("UDP message received: %s\n", udp_buffer);

        // Send UDP response
        sendto(udp_socket, udp_response,
            (int)strlen(udp_response), 0,
            (struct sockaddr*)&udp_client_address,
            udp_client_size);

        printf("UDP response sent successfully!\n");
    }
    else
    {
        printf("UDP receive failed. Error: %d\n", WSAGetLastError());
    }

    // Close UDP socket
    closesocket(udp_socket);
    WSACleanup();

    printf("\nTCP and UDP server stopped.\n");

    return 0;
}
