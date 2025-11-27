#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

#define PORT 8080
#define BUF 1024

int main() {
    int sockfd;
    char buffer[BUF];
    struct sockaddr_in servaddr;

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        return 1;
    }

    memset(&servaddr, 0, sizeof(servaddr));

    servaddr.sin_family = AF_INET;
    servaddr.sin_port   = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;  // or inet_addr("127.0.0.1");

    cout << "UDP Trigonometry Client. Type \"sin 30\" etc, or \"exit\" to quit.\n";

    while (true) {
        string msg;
        cout << "> ";
        getline(cin, msg);
        if (msg == "exit") break;

        sendto(sockfd, msg.c_str(), msg.size(), 0,
               (const struct sockaddr *)&servaddr, sizeof(servaddr));

        socklen_t len = sizeof(servaddr);
        int n = recvfrom(sockfd, buffer, BUF - 1, 0,
                         (struct sockaddr *)&servaddr, &len);
        if (n < 0) {
            perror("recvfrom failed");
            continue;
        }
        buffer[n] = '\0';
        cout << "Server: " << buffer << endl;
    }

    close(sockfd);
    return 0;
}
