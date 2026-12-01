#pragma once
#include "FirewallRule.cpp"
using namespace std;

class AllowRule : public FirewallRule {
public:
    AllowRule(int id, const string& ipAddress, int port, const string& protocol)
        : FirewallRule(id, ipAddress, port, protocol, "ALLOW") {
    }
};
