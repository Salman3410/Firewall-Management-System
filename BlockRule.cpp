#pragma once
#include "FirewallRule.cpp"
using namespace std;

class BlockRule : public FirewallRule {
public:
    BlockRule(int id, const string& ipAddress, int port, const string& protocol)
        : FirewallRule(id, ipAddress, port, protocol, "BLOCK") {
    }
};
