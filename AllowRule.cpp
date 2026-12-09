
#pragma once

#include "FirewallRule.cpp"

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

    // Decision Function
    string decision() const
    {
        return "TRAFFIC ALLOWED";
    }

    // Function Overriding
    void display() const override
    {
        cout << "\n===== ALLOW RULE =====\n";

        FirewallRule::display();

        cout << "Decision: " << decision() << endl;
    }
};
