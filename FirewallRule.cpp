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
    FirewallRule()
    {
        ruleID = 0;
        ipAddress = "";
        port = 0;
        protocol = "";
        action = "";
    }

    FirewallRule(int id, string ip, int p,
                 string pro, string act)
    {
        ruleID = id;
        ipAddress = ip;
        port = p;
        protocol = normalize(pro);
        action = normalize(act);
    }

    static string normalize(string value)
    {
        for (size_t i = 0; i < value.length(); i++)
        {
            if (value[i] >= 'a' && value[i] <= 'z')
                value[i] = value[i] - 32;
        }

        return value;
    }

    static bool isValidIPv4(string ip)
    {
        int octets = 0;
        int value = 0;
        int digits = 0;

        for (size_t i = 0; i <= ip.length(); i++)
        {
            if (i == ip.length() || ip[i] == '.')
            {
                if (digits == 0 || digits > 3 || value > 255)
                    return false;

                octets++;
                value = 0;
                digits = 0;
            }
            else
            {
                if (ip[i] < '0' || ip[i] > '9')
                    return false;

                value = value * 10 + (ip[i] - '0');
                digits++;
            }
        }

        return octets == 4;
    }

    static bool isValidProtocol(string pro)
    {
        pro = normalize(pro);
        return pro == "TCP" || pro == "UDP";
    }

    static bool isValidAction(string act)
    {
        act = normalize(act);
        return act == "ALLOW" || act == "BLOCK";
    }

    bool isValid(string &reason) const
    {
        if (ruleID <= 0)
            reason = "Invalid Rule ID";

        else if (!isValidIPv4(ipAddress))
            reason = "Invalid IP Address";

        else if (port < 1 || port > 65535)
            reason = "Invalid Port";

        else if (!isValidProtocol(protocol))
            reason = "Invalid Protocol";

        else if (!isValidAction(action))
            reason = "Invalid Action";

        else
        {
            reason = "Valid Rule";
            return true;
        }

        return false;
    }

    int getId() const { return ruleID; }
    string getIpAddress() const { return ipAddress; }
    int getPort() const { return port; }
    string getProtocol() const { return protocol; }
    string getAction() const { return action; }

    bool matchesTraffic(string ip, int p, string pro) const
    {
        return ipAddress == ip &&
               port == p &&
               protocol == normalize(pro);
    }

    virtual void display() const
    {
        cout << "\nRule ID: " << ruleID
             << "\nIP Address: " << ipAddress
             << "\nPort: " << port
             << "\nProtocol: " << protocol
             << "\nAction: " << action
             << "\n-------------------\n";
    }
};