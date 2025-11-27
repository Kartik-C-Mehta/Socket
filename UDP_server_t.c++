#include <iostream>
#include <cmath>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>
#include <sstream>

using namespace std;

#define PORT 8080
#define BUF 1024

double calc(const string &f, double deg, bool &ok) {
    double r = deg * M_PI / 180.0;
    ok = true;

    if (f == "sin")
        return sin(r);
    if (f == "cos")
        return cos(r);
    if (f == "tan")
        return tan(r);

    if (f == "cot") {
        double t = tan(r);
        if (fabs(t) < 1e-10) {
            ok = false;
            return 0;
        }
        return 1.0 / t;
    }

    if (f == "sec") {
        double c = cos(r);
        if (fabs(c) < 1e-10) {
            ok = false;
            return 0;
        }
        return 1.0 / c;
    }

    if (f == "cosec") {
        double s = sin(r);
        if (fabs(s) < 1e-10) {
            ok = false;
            return 0;
        }
        return 1.0 / s;
    }

    ok = false;
    return 0;
}

int main() {
    int sockfd;
    char buffer[BUF];
    struct sockaddr_in servaddr, cliaddr;

    // Create UDP socket  (difference from TCP: SOCK_DGRAM instead of SOCK_STREAM)
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        return 1;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    memset(&cliaddr, 0, sizeof(cliaddr));

    servaddr.sin_family      = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port        = htons(PORT);

    // Bind the socket with the server address
    if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        close(sockfd);
        return 1;
    }

    cout << "UDP Trigonometry Server running on port " << PORT << "...\n";
    cout << "Format: send \"<func> <angle>\" e.g. \"sin 30\"\n";

    while (true) {
        socklen_t len = sizeof(cliaddr);
        int n = recvfrom(sockfd, buffer, BUF - 1, 0,
                         (struct sockaddr *)&cliaddr, &len);
        if (n < 0) {
            perror("recvfrom failed");
            continue;
        }

        buffer[n] = '\0';
        cout << "Received: " << buffer << endl;

        // Parse function and degree
        string func;
        double deg;
        stringstream ss(buffer);
        ss >> func >> deg;

        bool ok;
        double ans = calc(func, deg, ok);
        string response;

        if (!ok) {
            response = "Error: invalid or undefined value (e.g., division by zero)";
        } else {
            response = "Result: " + to_string(ans);
        }

        sendto(sockfd, response.c_str(), response.size(), 0,
               (const struct sockaddr *)&cliaddr, len);
        cout << "Sent: " << response << endl;
    }

    close(sockfd);
    return 0;
}
