#pragma once

#include <iostream>
#include <string>
#include "FirewallRule.cpp"

using namespace std;

class BlockRule : public FirewallRule
{
public:

    // Constructor
    BlockRule(int id, const string& ip,
              int p, const string& pro)
        : FirewallRule(id, ip, p, pro, "BLOCK") {}

    // Security validation
    bool isSecure(string& reason) const
    {
        if (!isValid(reason))
            return false;

        if (getAction() != "BLOCK")
        {
            reason = "Invalid action for BlockRule.";
            return false;
        }

        reason = "Valid BLOCK rule.";
        return true;
    }

    // Decision function
    string decision() const
    {
        string reason;

        return isSecure(reason) ?
            "TRAFFIC BLOCKED" : "INVALID RULE";
    }

    // Function overriding
    void display() const override
    {
        cout << "\n===== BLOCK RULE =====\n";

        FirewallRule::display();

        string reason;
        bool valid = isSecure(reason);

        cout << (valid ? "Security: " : "Security Error: ")
             << reason
             << "\nDecision: "
             << (valid ? "TRAFFIC BLOCKED" : "INVALID RULE")
             << endl;
    }
};