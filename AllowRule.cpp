
#pragma once

#include "FirewallRule.cpp"

class AllowRule : public FirewallRule
{
public:

    AllowRule(int id, string ip, int port,
              string protocol)
        : FirewallRule(id, ip, port,
                       protocol, "ALLOW")
    {
    }

    string decision()
    {
        return "TRAFFIC ALLOWED";
    }

    void display() override
    {
        cout << "\n===== ALLOW RULE =====\n";

        FirewallRule::display();
    }
};
