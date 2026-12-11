#pragma once

#include <iostream>
#include <string>
#include "FirewallRule.cpp"

using namespace std;

class AllowRule : public FirewallRule
{
public:

    // Constructor
    AllowRule(int id, const string& ip,
              int p, const string& pro)
        : FirewallRule(id, ip, p, pro, "ALLOW") {}

    // Security validation
    bool isSecure(string& reason) const
    {
        if (!isValid(reason))
            return false;

        if (getAction() != "ALLOW")
        {
            reason = "Invalid action for AllowRule.";
            return false;
        }

        reason = "Valid ALLOW rule.";
        return true;
    }

    // Decision function
    string decision() const
    {
        string reason;

        return isSecure(reason) ?
            "TRAFFIC ALLOWED" : "INVALID RULE";
    }

    // Function overriding
    void display() const override
    {
        cout << "\n===== ALLOW RULE =====\n";

        FirewallRule::display();

        string reason;
        bool valid = isSecure(reason);

        cout << (valid ? "Security: " : "Security Error: ")
             << reason
             << "\nDecision: "
             << (valid ? "TRAFFIC ALLOWED" : "INVALID RULE")
             << endl;
    }
};