#pragma once
#include <iostream>
#include <string>

// Parent class: holds everything that ALL rules have in common.
class FirewallRule {
private:
    int id;                    // Rule ID (integer)
    std::string ipAddress;     // IPv4 address, e.g. "192.168.1.10"
    int port;                  // Port number, e.g. 80
    std::string protocol;      // Protocol, e.g. "TCP" or "UDP"
    std::string action;        // "ALLOW" or "BLOCK"

public:
    // Constructor: copies the given values into the object
    FirewallRule(int id, const std::string& ipAddress, int port,
                 const std::string& protocol, const std::string& action) {
        this->id = id;
        this->ipAddress = ipAddress;
        this->port = port;
        this->protocol = protocol;
        this->action = action;
    }

    // ----- Getters -----
    int getId() const { return id; }
    std::string getIpAddress() const { return ipAddress; }
    int getPort() const { return port; }
    std::string getProtocol() const { return protocol; }
    std::string getAction() const { return action; }

    // ----- Setters -----
    void setId(int newId) { id = newId; }
    void setIpAddress(const std::string& newIpAddress) { ipAddress = newIpAddress; }
    void setPort(int newPort) { port = newPort; }
    void setProtocol(const std::string& newProtocol) { protocol = newProtocol; }

    // ----- Display -----
    void display() const {
        std::cout << "Rule " << id << ": " << action << " " << ipAddress
                  << " port " << port << " (" << protocol << ")" << std::endl;
    }
};
