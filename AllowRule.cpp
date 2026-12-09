#pragma once

#include <iostream>
#include <string>
#include "FirewallRule.cpp"

using namespace std;

class AllowRule : public FirewallRule
{
public:

    // Constructor
    AllowRule(int id, string ip, int port,
              string protocol)
        : FirewallRule(id, ip, port,
                       protocol, "ALLOW")
    {
    }

    // Security Validation
    bool isSecure(string &reason) const
    {
        // Validate IP, port, protocol and rule ID
        if (!isValid(reason))
            return false;

        // Ensure action is ALLOW
        if (getAction() != "ALLOW")
        {
            reason = "Invalid action for AllowRule.";
            return false;
        }

        reason = "Valid ALLOW rule.";
        return true;
    }

    // Decision Function
    string decision() const
    {
        string reason;

        if (isSecure(reason))
            return "TRAFFIC ALLOWED";

        return "INVALID RULE";
    }

    // Function Overriding
    void display() const override
    {
        cout << "\n===== ALLOW RULE =====\n";

        FirewallRule::display();

        string reason;

        if (isSecure(reason))
            cout << "Security: " << reason << endl;
        else
            cout << "Security Error: " << reason << endl;

        cout << "Decision: " << decision() << endl;
    }
};