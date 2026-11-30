
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#pragma comment(lib, "Ws2_32.lib")

#define PORT 54000
#define BUFFER_SIZE 1024

int main(void)
{
    WSADATA wsa;
    SOCKET client_socket;
    struct sockaddr_in server_address;

    char message[] = "Hello from TCP Client!";
    char buffer[BUFFER_SIZE];

    int bytes_received;
    int i;
    int success_count = 0;
    int failed_count = 0;

    ULONGLONG start_time;
    ULONGLONG end_time;
    double response_time;

    SOCKET udp_socket;
    int udp_server_size;
    int udp_bytes_received;
    char udp_message[] = "Hello from UDP Client!";

    printf("====================================\n");
    printf("       TCP NETWORK MONITOR CLIENT\n");
    printf("====================================\n");

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        printf("Winsock initialization failed.\n");
        return 1;
    }

    // Create TCP socket
    client_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (client_socket == INVALID_SOCKET)
    {
        printf("TCP socket creation failed.\n");
        WSACleanup();
        return 1;
    }

    // Configure server address
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;

    if (InetPtonA(AF_INET, "127.0.0.1",
        &server_address.sin_addr) != 1)
    {
        printf("Invalid server address.\n");
        closesocket(client_socket);
        WSACleanup();
        return 1;
    }

    server_address.sin_port = htons(PORT);

    // Connect to TCP server
    printf("\nConnecting to TCP server...\n");

    if (connect(client_socket,
        (struct sockaddr*)&server_address,
        sizeof(server_address)) == SOCKET_ERROR)
    {
        printf("Connection failed. Error: %d\n", WSAGetLastError());
        closesocket(client_socket);
        WSACleanup();
        return 1;
    }

    printf("Connected successfully!\n");

    // Perform five TCP tests
    printf("\n========== TCP CONNECTION TESTS ==========\n");

    for (i = 0; i < 5; i++)
    {
        start_time = GetTickCount64();

        // Send TCP message
        if (send(client_socket, message,
            (int)strlen(message), 0) == SOCKET_ERROR)
        {
            printf("\nTCP Test %d: Failed to send.\n", i + 1);
            failed_count++;
            break;
        }

        // Receive TCP response
        bytes_received = recv(client_socket, buffer,
            BUFFER_SIZE - 1, 0);

        end_time = GetTickCount64();

        if (bytes_received > 0)
        {
            buffer[bytes_received] = '\0';

            response_time = (double)(end_time - start_time);

            printf("\nTCP Test %d: SUCCESS\n", i + 1);
            printf("Server response: %s\n", buffer);
            printf("Response time: %.2f ms\n", response_time);

            success_count++;
        }
        else
        {
            printf("\nTCP Test %d: FAILED\n", i + 1);
            failed_count++;
            break;
        }
    }

    // Display TCP statistics
    printf("\n========== TCP STATISTICS ==========\n");
    printf("Successful tests: %d\n", success_count);
    printf("Failed tests: %d\n", failed_count);
    printf("====================================\n");

    // Close TCP connection
    closesocket(client_socket);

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

    printf("\n========== UDP CONNECTION TEST ==========\n");
    printf("Sending UDP message...\n");

    // Send UDP message
    if (sendto(udp_socket, udp_message,
        (int)strlen(udp_message), 0,
        (struct sockaddr*)&server_address,
        sizeof(server_address)) == SOCKET_ERROR)
    {
        printf("UDP send failed. Error: %d\n", WSAGetLastError());
        closesocket(udp_socket);
        WSACleanup();
        return 1;
    }

    printf("UDP message sent successfully!\n");

    // Receive UDP response
    udp_server_size = sizeof(server_address);

    udp_bytes_received = recvfrom(udp_socket, buffer,
        BUFFER_SIZE - 1, 0,
        (struct sockaddr*)&server_address,
        &udp_server_size);

    if (udp_bytes_received >= 0)
    {
        buffer[udp_bytes_received] = '\0';

        printf("UDP Server response: %s\n", buffer);
        printf("UDP communication successful!\n");
    }
    else
    {
        printf("UDP response failed. Error: %d\n", WSAGetLastError());
    }

    // Close UDP socket
    closesocket(udp_socket);

    WSACleanup();

    printf("\nTCP and UDP client finished.\n");

    return 0;
}
