
#pragma once

#include "FirewallRule.cpp"

class BlockRule : public FirewallRule
{
public:

    BlockRule(int id, string ip, int port,
              string protocol)
        : FirewallRule(id, ip, port,
                       protocol, "BLOCK")
    {
    }

    string decision()
    {
        return "TRAFFIC BLOCKED";
    }

    void display() override
    {
        cout << "\n===== BLOCK RULE =====\n";

        FirewallRule::display();
    }
};
