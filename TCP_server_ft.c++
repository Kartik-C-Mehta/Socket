#include <iostream>
#include <fstream>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

#define PORT 8080
#define BUF 1024

int main() {
    int sfd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{AF_INET, htons(PORT), INADDR_ANY};
    bind(sfd, (sockaddr*)&addr, sizeof(addr));
    listen(sfd, 1);
    cout << "Server listening on port " << PORT << "...\n";

    int cli = accept(sfd, nullptr, nullptr);
    ofstream out("received_file", ios::binary);
    char buf[BUF];
    int n;
    while ((n = read(cli, buf, BUF)) > 0)
        out.write(buf, n);

    cout << "File received and saved as 'received_file'.\n";
    out.close(); close(cli); close(sfd);
}
