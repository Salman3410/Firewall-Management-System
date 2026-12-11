#pragma once
#include <iostream>
#include <string>
#include "TerminalColors.h"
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

    // Default constructor
    FirewallRule()
        : ruleID(0), port(0) {}

    // Parameterized constructor
    FirewallRule(int id, const string& ip, int p,
                 const string& pro, const string& act)
        : ruleID(id), ipAddress(ip), port(p),
          protocol(normalize(pro)), action(normalize(act)) {}

    virtual ~FirewallRule() {}

    // Convert to uppercase
    static string normalize(string value)
    {
        for (char& ch : value)
            if (ch >= 'a' && ch <= 'z')
                ch -= 'a' - 'A';

        return value;
    }

    // Validate IPv4 address
    static bool isValidIPv4(const string& ip)
    {
        size_t start = 0;
        int octets = 0;

        while (start < ip.length())
        {
            size_t end = ip.find('.', start);

            if (end == string::npos)
                end = ip.length();

            size_t length = end - start;

            // Check octet length
            if (length == 0 || length > 3)
                return false;

            // Reject leading zeros
            if (length > 1 && ip[start] == '0')
                return false;

            int value = 0;

            for (size_t i = start; i < end; i++)
            {
                if (ip[i] < '0' || ip[i] > '9')
                    return false;

                value = value * 10 + ip[i] - '0';
            }

            // Check range (0-255)
            if (value > 255)
                return false;

            octets++;

            if (end == ip.length())
                return octets == 4;

            start = end + 1;
        }

        return false;
    }

    // Validate protocol and action
    static bool isValidProtocol(const string& pro)
    {
        string p = normalize(pro);
        return p == "TCP" || p == "UDP";
    }

    static bool isValidAction(const string& act)
    {
        string a = normalize(act);
        return a == "ALLOW" || a == "BLOCK";
    }

    // Validate complete rule
    bool isValid(string& reason) const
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

    // Getters
    int getId() const { return ruleID; }
    string getIpAddress() const { return ipAddress; }
    int getPort() const { return port; }
    string getProtocol() const { return protocol; }
    string getAction() const { return action; }

    // Match network traffic
    bool matchesTraffic(
        const string& ip,
        int p,
        const string& pro
    ) const
    {
        return ipAddress == ip &&
               port == p &&
               protocol == normalize(pro);
    }

    // Virtual display function
    virtual void display() const
    {
        cout << FMSColor::CYAN
             << "\n----------------------------------------\n"
             << "          FIREWALL RULE DETAILS\n"
             << "----------------------------------------\n"
             << FMSColor::RESET;
    
        cout << FMSColor::CYAN << "Rule ID      : " << FMSColor::RESET
             << ruleID << endl;
    
        cout << FMSColor::CYAN << "IP Address   : " << FMSColor::RESET
             << ipAddress << endl;
    
        cout << FMSColor::CYAN << "Port         : " << FMSColor::RESET
             << port << endl;
    
        cout << FMSColor::CYAN << "Protocol     : " << FMSColor::RESET
             << protocol << endl;
    
        cout << FMSColor::CYAN << "Action       : " << FMSColor::RESET
             << (action == "ALLOW" ? FMSColor::GREEN : FMSColor::RED)
             << action << FMSColor::RESET << endl;
    
        cout << FMSColor::CYAN
             << "----------------------------------------"
             << FMSColor::RESET << endl;
    }
};