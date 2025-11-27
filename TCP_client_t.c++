#include <iostream>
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

    string funcs[]={"sin","cos","tan","cot","sec","cosec"};
    cout << "1.sin 2.cos 3.tan 4.cot 5.sec 6.cosec\nEnter choice: ";
    int ch; cin >> ch;
    if (ch<1||ch>6) return cout<<"Invalid!\n",0;
    double deg; cout << "Angle in degrees: "; cin >> deg;

    string msg = funcs[ch-1] + " " + to_string(deg);
    send(sock, msg.c_str(), msg.size(), 0);
    cout << "Sent: " << msg << endl;

    char buf[BUF]; int n = read(sock, buf, BUF);
    buf[n]='\0';
    cout << "Result: " << buf << endl;

    close(sock);
}
