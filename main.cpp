
#include <iostream>

#include "AllowRule.cpp"
#include "BlockRule.cpp"
#include "FileHandler.cpp"

using namespace std;

int main()
{
    // Create Firewall Rules
    AllowRule allow(1, "192.168.1.10", 80, "TCP");

    BlockRule block(2, "10.0.0.5", 22, "TCP");

    // Create File Handler
    FileHandler files("firewall.txt", "activity_log.txt");

    const int MAX_RULES = 100;

    FirewallRule rules[MAX_RULES];

    // Load Existing Rules
    int count = files.loadRules(rules, MAX_RULES);

    cout << "\n===== FIREWALL MANAGEMENT SYSTEM =====\n";

    cout << "\n--- Created Rules ---" << endl;

    allow.display();

    block.display();

    // Check Duplicate Rules
    bool exists1 = false;
    bool exists2 = false;

    for (int i = 0; i < count; i++)
    {
        if (rules[i].getId() == allow.getId())
        {
            exists1 = true;
        }

        if (rules[i].getId() == block.getId())
        {
            exists2 = true;
        }
    }

    // Save Allow Rule
    if (!exists1 && count < MAX_RULES)
    {
        files.appendRule(allow);

        files.logActivity(allow);

        count++;

        cout << "\nAllow rule saved successfully!" << endl;
    }
    else if (exists1)
    {
        cout << "\nAllow rule already exists!" << endl;
    }

    // Save Block Rule
    if (!exists2 && count < MAX_RULES)
    {
        files.appendRule(block);

        files.logActivity(block);

        count++;

        cout << "\nBlock rule saved successfully!" << endl;
    }
    else if (exists2)
    {
        cout << "\nBlock rule already exists!" << endl;
    }

    // Load Updated Rules
    count = files.loadRules(rules, MAX_RULES);

    cout << "\n--- Loaded Rules from File ---" << endl;

    cout << "Total Rules: " << count << endl;

    for (int i = 0; i < count; i++)
    {
        rules[i].display();
    }

    // Display Activity Log
    cout << "\n--- Activity Log ---" << endl;

    files.showLog();

    cout << "\nProgram finished successfully!" << endl;

    return 0;
}
