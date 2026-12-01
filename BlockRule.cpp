#include "BlockRule.h"

// We pass "BLOCK" up to the parent constructor, so the user never has to type it.
BlockRule::BlockRule(int id, const std::string& ipAddress, int port, const std::string& protocol)
    : FirewallRule(id, ipAddress, port, protocol, "BLOCK") {
}
