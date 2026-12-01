#include <iostream>
#include "AllowRule.cpp"
#include "BlockRule.cpp"
#include "FileHandler.cpp"
using namespace std;

int main() {

    AllowRule allow(1, "192.168.1.10", 80, "TCP");
    BlockRule block(2, "10.0.0.5", 22, "TCP");

    FileHandler files("firewall.txt", "activity_log.txt");

    const int MAX_RULES = 100;
    FirewallRule rules[MAX_RULES];

    int count = files.loadRules(rules, MAX_RULES);

    cout << "--- Created Rules ---" << endl;

    allow.display();
    block.display();

    bool exists1 = false, exists2 = false, exists3 = false;

    for (int i = 0; i < count; i++) {
        if (rules[i].getId() == allow.getId())
            exists1 = true;

        if (rules[i].getId() == block.getId())
            exists2 = true;
    }

    if (!exists1 && count < MAX_RULES) {
        files.appendRule(allow);
        files.logActivity(allow);
        cout << "\nAllow rule saved successfully!" << endl;
    }

    if (!exists2 && count < MAX_RULES) {
        files.appendRule(block);
        files.logActivity(block);
        cout << "Block rule saved successfully!" << endl;
    }

    count = files.loadRules(rules, MAX_RULES);

    cout << "\n--- Loaded Rules from File ---" << endl;

    cout << "Total Rules: " << count << endl;

    for (int i = 0; i < count; i++) {
        rules[i].display();
    }

    cout << "\n--- Activity Log ---" << endl;

    files.showLog();

    return 0;
}