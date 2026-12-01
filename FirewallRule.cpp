#include "FirewallRule.h"
#include <iostream>

// Constructor: copies the given values into the object
FirewallRule::FirewallRule(int id, const std::string& ipAddress, int port,
                           const std::string& protocol, const std::string& action) {
    this->id = id;
    this->ipAddress = ipAddress;
    this->port = port;
    this->protocol = protocol;
    this->action = action;
}

// ----- Getters -----
int FirewallRule::getId() const {
    return id;
}

std::string FirewallRule::getIpAddress() const {
    return ipAddress;
}

int FirewallRule::getPort() const {
    return port;
}

std::string FirewallRule::getProtocol() const {
    return protocol;
}

std::string FirewallRule::getAction() const {
    return action;
}

// ----- Setters -----
void FirewallRule::setId(int newId) {
    id = newId;
}

void FirewallRule::setIpAddress(const std::string& newIpAddress) {
    ipAddress = newIpAddress;
}

void FirewallRule::setPort(int newPort) {
    port = newPort;
}

void FirewallRule::setProtocol(const std::string& newProtocol) {
    protocol = newProtocol;
}

// ----- Display -----
void FirewallRule::display() const {
    std::cout << "Rule " << id << ": " << action << " " << ipAddress
              << " port " << port << " (" << protocol << ")" << std::endl;
}
