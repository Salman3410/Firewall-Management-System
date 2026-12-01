#pragma once
#include "FirewallRule.cpp"

// Child class: an AllowRule IS A FirewallRule whose action is always "ALLOW".
class AllowRule : public FirewallRule {
public:
    // We pass "ALLOW" up to the parent constructor, so the user never has to type it.
    AllowRule(int id, const std::string& ipAddress, int port, const std::string& protocol)
        : FirewallRule(id, ipAddress, port, protocol, "ALLOW") {
    }
};
