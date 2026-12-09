#pragma once

#include <iostream>
#include <string>
#include "FirewallRule.cpp"

using namespace std;

class BlockRule : public FirewallRule
{
public:

    // Constructor
    BlockRule(int id, string ip, int port,
              string protocol)
        : FirewallRule(id, ip, port,
                       protocol, "BLOCK")
    {
    }

    // Security Validation
    bool isSecure(string &reason) const
    {
        // Validate IP, port, protocol and rule ID
        if (!isValid(reason))
            return false;

        // Ensure action is BLOCK
        if (getAction() != "BLOCK")
        {
            reason = "Invalid action for BlockRule.";
            return false;
        }

        reason = "Valid BLOCK rule.";
        return true;
    }

    // Decision Function
    string decision() const
    {
        string reason;

        if (isSecure(reason))
            return "TRAFFIC BLOCKED";

        return "INVALID RULE";
    }

    // Function Overriding
    void display() const override
    {
        cout << "\n===== BLOCK RULE =====\n";

        FirewallRule::display();

        string reason;

        if (isSecure(reason))
            cout << "Security: " << reason << endl;
        else
            cout << "Security Error: " << reason << endl;

        cout << "Decision: " << decision() << endl;
    }
};