
#pragma once

#include <iostream>
#include <string>

using namespace std;

class FirewallRule
{
protected:
    int ruleID;
    string ipAddress;
    int port;
    string protocol;
    string action;

public:

    // Default Constructor
    FirewallRule()
    {
        ruleID = 0;
        ipAddress = "";
        port = 0;
        protocol = "";
        action = "";
    }

    // Parameterized Constructor
    FirewallRule(int id, string ip, int p,
                 string pro, string act)
    {
        ruleID = id;
        ipAddress = ip;
        port = p;
        protocol = pro;
        action = act;
    }

    // Virtual Destructor
    virtual ~FirewallRule()
    {
    }

    // Getter Functions
    int getId() const
    {
        return ruleID;
    }

    string getIpAddress() const
    {
        return ipAddress;
    }

    int getPort() const
    {
        return port;
    }

    string getProtocol() const
    {
        return protocol;
    }

    string getAction() const
    {
        return action;
    }

    // Check Traffic
    bool matchesTraffic(string ip, int p,
                        string pro) const
    {
        return (ipAddress == ip &&
                port == p &&
                protocol == pro);
    }

    // Virtual Display Function
    virtual void display() const
    {
        cout << "\nRule ID: " << ruleID;
        cout << "\nIP Address: " << ipAddress;
        cout << "\nPort: " << port;
        cout << "\nProtocol: " << protocol;
        cout << "\nAction: " << action;
        cout << "\n-----------------------\n";
    }
};
