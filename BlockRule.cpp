#pragma once
#include <iostream>
#include <string>
#include "FirewallRule.cpp"
#include "TerminalColors.h"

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
        cout << FMSColor::RED
             << "\n========== BLOCK RULE =========="
             << FMSColor::RESET << endl;
    
        FirewallRule::display();
    
        string reason;
        bool valid = isSecure(reason);
    
        cout << (valid ? FMSColor::GREEN : FMSColor::RED)
             << (valid ? "Security: " : "Security Error: ")
             << reason << FMSColor::RESET;
    
        cout << "\nDecision: "
             << (valid ? FMSColor::RED : FMSColor::RED)
             << (valid ? "TRAFFIC BLOCKED" : "INVALID RULE")
             << FMSColor::RESET << endl;
    }
};