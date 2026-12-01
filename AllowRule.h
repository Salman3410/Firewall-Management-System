#pragma once
#include "FirewallRule.h"

// Child class: an AllowRule IS A FirewallRule whose action is always "ALLOW".
class AllowRule : public FirewallRule {
public:
    AllowRule(int id, const std::string& ipAddress, int port, const std::string& protocol);
};
