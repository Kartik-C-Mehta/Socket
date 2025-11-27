#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAXLINE 1024

int main() {
    int sockfd;
    char buffer[MAXLINE];
    const char* hello = "Hello from client";
    sockaddr_in servaddr{};

    // Create UDP socket
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Socket creation failed");
        return 1;
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    socklen_t len = sizeof(servaddr);

    sendto(sockfd, hello, strlen(hello), 0, (sockaddr*)&servaddr, len);
    std::cout << "Hello message sent.\n";

    int n = recvfrom(sockfd, buffer, MAXLINE, 0, (sockaddr*)&servaddr, &len);
    buffer[n] = '\0';
    std::cout << "Server: " << buffer << '\n';

    close(sockfd);
    return 0;
}
