#pragma once
#include <iostream>
#include <string>
using namespace std;

class FirewallRule {
private:
    int id;                   
    string ipAddress;     
    int port;                  
    string protocol;      
    string action;       

public:
    
    FirewallRule() : id(0), ipAddress(""), port(0), protocol(""), action("") {
    }

    FirewallRule(int id, const string& ipAddress, int port,
                 const string& protocol, const string& action) {
        this->id = id;
        this->ipAddress = ipAddress;
        this->port = port;
        this->protocol = protocol;
        this->action = action;
    }

    int getId() const { return id; }
    string getIpAddress() const { return ipAddress; }
    int getPort() const { return port; }
    string getProtocol() const { return protocol; }
    string getAction() const { return action; }

    void setId(int newId) { id = newId; }
    void setIpAddress(const string& newIpAddress) { ipAddress = newIpAddress; }
    void setPort(int newPort) { port = newPort; }
    void setProtocol(const string& newProtocol) { protocol = newProtocol; }


    void display() const {
        cout << "Rule " << id << ": " << action << " " << ipAddress
                  << " port " << port << " (" << protocol << ")" << std::endl;
    }
};
