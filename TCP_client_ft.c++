#include <iostream>
#include <fstream>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

#define PORT 8080
#define BUF 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serv{AF_INET, htons(PORT)};
    inet_pton(AF_INET, "127.0.0.1", &serv.sin_addr);
    connect(sock, (sockaddr*)&serv, sizeof(serv));

    string fname;
    cout << "Enter filename to send: ";
    cin >> fname;

    ifstream in(fname, ios::binary);
    if (!in) return cout << "File not found!\n", 1;

    char buf[BUF];
    while (in.read(buf, BUF) || in.gcount())
        send(sock, buf, in.gcount(), 0);

    cout << "File sent successfully.\n";
    in.close(); close(sock);
}
