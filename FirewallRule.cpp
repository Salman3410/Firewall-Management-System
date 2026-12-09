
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

    FirewallRule(int id, string ip, int p,
                 string pro, string act)
    {
        ruleID = id;
        ipAddress = ip;
        port = p;
        protocol = pro;
        action = act;
    }

    virtual ~FirewallRule() {}

    int getId()
    {
        return ruleID;
    }

    string getIpAddress()
    {
        return ipAddress;
    }

    int getPort()
    {
        return port;
    }

    string getProtocol()
    {
        return protocol;
    }

    string getAction()
    {
        return action;
    }

    bool matchesTraffic(string ip, int p,
                        string pro)
    {
        return (ipAddress == ip &&
                port == p &&
                protocol == pro);
    }

    virtual void display()
    {
        cout << "\nRule ID: " << ruleID;
        cout << "\nIP Address: " << ipAddress;
        cout << "\nPort: " << port;
        cout << "\nProtocol: " << protocol;
        cout << "\nAction: " << action;
        cout << "\n-----------------------\n";
    }
};
