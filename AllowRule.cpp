#include "AllowRule.h"

// We pass "ALLOW" up to the parent constructor, so the user never has to type it.
AllowRule::AllowRule(int id, const std::string& ipAddress, int port, const std::string& protocol)
    : FirewallRule(id, ipAddress, port, protocol, "ALLOW") {
}
