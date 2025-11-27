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

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);

    connect(sockfd, (sockaddr*)&servaddr, sizeof(servaddr));

    write(sockfd, hello, strlen(hello));
    std::cout << "Hello message sent.\n";

    int n = read(sockfd, buffer, MAXLINE);
    buffer[n] = '\0';
    std::cout << "Server: " << buffer << "\n";

    close(sockfd);
    return 0;
}
