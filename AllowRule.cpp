#pragma once
#include <iostream>
#include <string>
#include "FirewallRule.cpp"
#include "TerminalColors.h"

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
        cout << FMSColor::GREEN
             << "\n========== ALLOW RULE =========="
             << FMSColor::RESET << endl;
    
        FirewallRule::display();
    
        string reason;
        bool valid = isSecure(reason);
    
        cout << (valid ? FMSColor::GREEN : FMSColor::RED)
             << (valid ? "Security: " : "Security Error: ")
             << reason << FMSColor::RESET;
    
        cout << "\nDecision: "
             << (valid ? FMSColor::GREEN : FMSColor::RED)
             << (valid ? "TRAFFIC ALLOWED" : "INVALID RULE")
             << FMSColor::RESET << endl;
    }
};