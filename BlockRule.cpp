
#pragma once

#include "FirewallRule.cpp"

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

    // Decision Function
    string decision() const
    {
        return "TRAFFIC BLOCKED";
    }

    // Function Overriding
    void display() const override
    {
        cout << "\n===== BLOCK RULE =====\n";

        FirewallRule::display();

        cout << "Decision: " << decision() << endl;
    }
};
