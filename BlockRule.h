#pragma once
#include "FirewallRule.h"

// Child class: a BlockRule IS A FirewallRule whose action is always "BLOCK".
class BlockRule : public FirewallRule {
public:
    BlockRule(int id, const std::string& ipAddress, int port, const std::string& protocol);
};
