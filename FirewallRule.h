#pragma once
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
    // Constructor
    FirewallRule(int id, const std::string& ipAddress, int port,
                 const std::string& protocol, const std::string& action);

    // Getters (read the private data)
    int getId() const;
    std::string getIpAddress() const;
    int getPort() const;
    std::string getProtocol() const;
    std::string getAction() const;

    // Setters (change the private data)
    void setId(int newId);
    void setIpAddress(const std::string& newIpAddress);
    void setPort(int newPort);
    void setProtocol(const std::string& newProtocol);

    // Print the rule on the screen
    void display() const;
};
