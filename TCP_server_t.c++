#include <iostream>
#include <cmath>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

#define PORT 8080
#define BUF 1024

double calc(string f, double deg, bool &ok) {
    double r = deg * M_PI / 180.0; ok = true;
    if (f=="sin") 
	return sin(r);
    if (f=="cos") 
	return cos(r);
    if (f=="tan") 
	return tan(r);
    if (f=="cot") { 
	double t = tan(r); 
	if (fabs(t)<1e-10) 
		return ok=false,0;
	        return 1/t; }
    if (f=="sec") { 
	double c = cos(r); 
	if (fabs(c)<1e-10) 
		return ok=false,0;
		return 1/c; }
    if (f=="cosec"){ 
	double s=sin(r); 
	if(fabs(s)<1e-10)
		return ok=false,0;
		return 1/s; }
    		ok=false; return 0;
}

int main() {
    int sfd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{AF_INET, htons(PORT), INADDR_ANY};
    bind(sfd, (sockaddr*)&addr, sizeof(addr));
    listen(sfd, 1);
    cout << "Server listening on port " << PORT << "...\n";

    int cli = accept(sfd, nullptr, nullptr);
    char buf[BUF]; int n = read(cli, buf, BUF);
    buf[n]='\0'; string f, out; double deg; bool ok;
    size_t p = string(buf).find(' ');
    if (p==string::npos) out="Invalid input";
    else {
        f = string(buf).substr(0,p);
        try { deg = stod(string(buf).substr(p+1)); out = ok? to_string(calc(f,deg,ok)) : "Math error"; }
        catch(...) { out="Invalid number"; }
    }
    send(cli, out.c_str(), out.size(), 0);
    cout << "Sent: " << out << endl;
    close(cli); close(sfd);
}
