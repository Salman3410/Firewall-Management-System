#pragma once
#include "FirewallRule.cpp"

// Child class: a BlockRule IS A FirewallRule whose action is always "BLOCK".
class BlockRule : public FirewallRule {
public:
    // We pass "BLOCK" up to the parent constructor, so the user never has to type it.
    BlockRule(int id, const std::string& ipAddress, int port, const std::string& protocol)
        : FirewallRule(id, ipAddress, port, protocol, "BLOCK") {
    }
};
