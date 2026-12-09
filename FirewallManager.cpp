#pragma once

#include <iostream>
#include <string>
#include <sstream>

#include "AllowRule.cpp"
#include "BlockRule.cpp"

using namespace std;

class FirewallManager
{
private:

    static const int MAX_RULES = 100;

    FirewallRule* rules[MAX_RULES];

    int count;

    // Search rule by ID
    int searchID(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (rules[i]->getId() == id)
                return i;
        }

        return -1;
    }

    // Search rule by IP
    int searchIP(string ip)
    {
        for (int i = 0; i < count; i++)
        {
            if (rules[i]->getIpAddress() == ip)
                return i;
        }

        return -1;
    }

    // Validate integer input
    bool readInteger(string message, int minimum,
                     int maximum, int& value)
    {
        while (true)
        {
            cout << message;

            string input;

            if (!getline(cin, input))
                return false;

            stringstream ss(input);

            int number;
            char extra;

            if ((ss >> number) && !(ss >> extra) &&
                number >= minimum && number <= maximum)
            {
                value = number;
                return true;
            }

            cout << "Invalid input! Try again.\n";
        }
    }

    // Validate text input
    bool readText(string message, string& value)
    {
        while (true)
        {
            cout << message;

            if (!getline(cin, value))
                return false;

            if (!value.empty())
                return true;

            cout << "Input cannot be empty!\n";
        }
    }

    // SECURITY: Check rule validity and conflicts
    bool validateRule(FirewallRule* newRule,
                      int ignoreIndex, string& reason)
    {
        if (newRule == nullptr)
        {
            reason = "Invalid rule.";
            return false;
        }

        // Validate IP, port, protocol, action and ID
        if (!newRule->isValid(reason))
            return false;

        for (int i = 0; i < count; i++)
        {
            if (i == ignoreIndex)
                continue;

            // Check unique Rule ID
            if (rules[i]->getId() == newRule->getId())
            {
                reason = "Rule ID already exists!";
                return false;
            }

            // Check same IP, port and protocol
            bool sameTraffic =
                rules[i]->getIpAddress() ==
                newRule->getIpAddress() &&

                rules[i]->getPort() ==
                newRule->getPort() &&

                rules[i]->getProtocol() ==
                newRule->getProtocol();

            if (sameTraffic)
            {
                // Check exact duplicate
                if (rules[i]->getAction() ==
                    newRule->getAction())
                {
                    reason = "Duplicate rule detected!";
                    return false;
                }

                // Check ALLOW/BLOCK conflict
                else
                {
                    reason = "Conflicting ALLOW/BLOCK rule detected!";
                    return false;
                }
            }
        }

        reason = "Rule validation successful!";
        return true;
    }

public:

    // Constructor
    FirewallManager()
    {
        count = 0;

        for (int i = 0; i < MAX_RULES; i++)
        {
            rules[i] = nullptr;
        }
    }

    // Destructor
    ~FirewallManager()
    {
        for (int i = 0; i < count; i++)
        {
            delete rules[i];
        }
    }

    // ADD RULE
    void addRule()
    {
        if (count >= MAX_RULES)
        {
            cout << "Storage is full!\n";
            return;
        }

        int id, port, choice;
        string ip, protocol, reason;

        if (!readInteger("Enter Rule ID: ",
                         1, 2147483647, id))
            return;

        // Validate IP
        while (true)
        {
            if (!readText("Enter IP Address: ", ip))
                return;

            if (FirewallRule::isValidIPv4(ip))
                break;

            cout << "Invalid IPv4 Address!\n";
        }

        // Validate port
        if (!readInteger("Enter Port (1-65535): ",
                         1, 65535, port))
            return;

        // Validate protocol
        while (true)
        {
            if (!readText("Enter Protocol (TCP/UDP): ",
                          protocol))
                return;

            protocol = FirewallRule::normalize(protocol);

            if (FirewallRule::isValidProtocol(protocol))
                break;

            cout << "Invalid Protocol! Use TCP or UDP.\n";
        }

        cout << "\n1. ALLOW";
        cout << "\n2. BLOCK\n";

        if (!readInteger("Choose Action: ", 1, 2, choice))
            return;

        FirewallRule* newRule = nullptr;

        if (choice == 1)
        {
            newRule = new AllowRule(
                id, ip, port, protocol
            );
        }
        else
        {
            newRule = new BlockRule(
                id, ip, port, protocol
            );
        }

        // SECURITY: Validate duplicate and conflict rules
        if (!validateRule(newRule, -1, reason))
        {
            cout << "Security Error: " << reason << endl;

            delete newRule;
            return;
        }

        rules[count] = newRule;

        count++;

        cout << "Rule added successfully!\n";
    }

    // DISPLAY RULES
    void displayRules()
    {
        if (count == 0)
        {
            cout << "No rules available!\n";
            return;
        }

        for (int i = 0; i < count; i++)
        {
            rules[i]->display();
        }
    }

    // SEARCH RULE
    void searchRule()
    {
        int choice, index = -1;

        if (!readInteger(
            "\n1. Search by ID\n2. Search by IP\nEnter choice: ",
            1, 2, choice))
            return;

        if (choice == 1)
        {
            int id;

            if (!readInteger("Enter Rule ID: ",
                             1, 2147483647, id))
                return;

            index = searchID(id);
        }
        else
        {
            string ip;

            if (!readText("Enter IP Address: ", ip))
                return;

            if (!FirewallRule::isValidIPv4(ip))
            {
                cout << "Invalid IP Address!\n";
                return;
            }

            index = searchIP(ip);
        }

        if (index == -1)
        {
            cout << "Rule not found!\n";
        }
        else
        {
            rules[index]->display();
        }
    }

    // UPDATE RULE
    void updateRule()
    {
        int id, port, choice;
        string ip, protocol, reason;

        if (!readInteger("Enter Rule ID to update: ",
                         1, 2147483647, id))
            return;

        int index = searchID(id);

        if (index == -1)
        {
            cout << "Rule not found!\n";
            return;
        }

        // Validate new IP
        while (true)
        {
            if (!readText("Enter New IP: ", ip))
                return;

            if (FirewallRule::isValidIPv4(ip))
                break;

            cout << "Invalid IP Address!\n";
        }

        if (!readInteger("Enter New Port: ",
                         1, 65535, port))
            return;

        while (true)
        {
            if (!readText("Enter New Protocol: ", protocol))
                return;

            protocol = FirewallRule::normalize(protocol);

            if (FirewallRule::isValidProtocol(protocol))
                break;

            cout << "Invalid Protocol!\n";
        }

        cout << "\n1. ALLOW";
        cout << "\n2. BLOCK\n";

        if (!readInteger("Choose Action: ", 1, 2, choice))
            return;

        FirewallRule* updatedRule = nullptr;

        if (choice == 1)
        {
            updatedRule = new AllowRule(
                id, ip, port, protocol
            );
        }
        else
        {
            updatedRule = new BlockRule(
                id, ip, port, protocol
            );
        }

        // SECURITY: Check conflicts excluding current rule
        if (!validateRule(updatedRule, index, reason))
        {
            cout << "Update rejected: " << reason << endl;

            delete updatedRule;
            return;
        }

        delete rules[index];

        rules[index] = updatedRule;

        cout << "Rule updated successfully!\n";
    }

    // DELETE RULE
    void deleteRule()
    {
        int id;

        if (!readInteger("Enter Rule ID to delete: ",
                         1, 2147483647, id))
            return;

        int index = searchID(id);

        if (index == -1)
        {
            cout << "Rule not found!\n";
            return;
        }

        delete rules[index];

        for (int i = index; i < count - 1; i++)
        {
            rules[i] = rules[i + 1];
        }

        count--;

        rules[count] = nullptr;

        cout << "Rule deleted successfully!\n";
    }

    // CHECK NETWORK TRAFFIC
    void checkTraffic()
    {
        string ip, protocol;
        int port;

        if (!readText("Enter IP Address: ", ip))
            return;

        if (!FirewallRule::isValidIPv4(ip))
        {
            cout << "Invalid IP Address!\n";
            return;
        }

        if (!readInteger("Enter Port: ",
                         1, 65535, port))
            return;

        if (!readText("Enter Protocol: ", protocol))
            return;

        protocol = FirewallRule::normalize(protocol);

        if (!FirewallRule::isValidProtocol(protocol))
        {
            cout << "Invalid Protocol!\n";
            return;
        }

        bool allowFound = false;

        // Check all matching rules
        for (int i = 0; i < count; i++)
        {
            if (rules[i]->matchesTraffic(
                ip, port, protocol))
            {
                // BLOCK has priority
                if (rules[i]->getAction() == "BLOCK")
                {
                    cout << "\nDecision: BLOCK\n";
                    return;
                }

                if (rules[i]->getAction() == "ALLOW")
                {
                    allowFound = true;
                }
            }
        }

        // DEFAULT DENY POLICY
        if (allowFound)
        {
            cout << "\nDecision: ALLOW\n";
        }
        else
        {
            cout << "\nDecision: BLOCK\n";
            cout << "Default Deny Policy Applied!\n";
        }
    }

    // MAIN MENU
    void menu()
    {
        int choice;

        do
        {
            cout << "\n===== FIREWALL MANAGEMENT =====\n";

            cout << "\n1. Add Rule";
            cout << "\n2. Display Rules";
            cout << "\n3. Search Rule";
            cout << "\n4. Update Rule";
            cout << "\n5. Delete Rule";
            cout << "\n6. Check Traffic";
            cout << "\n7. Exit";

            if (!readInteger("\n\nEnter Choice: ",
                             1, 7, choice))
                break;

            switch (choice)
            {
                case 1:
                    addRule();
                    break;

                case 2:
                    displayRules();
                    break;

                case 3:
                    searchRule();
                    break;

                case 4:
                    updateRule();
                    break;

                case 5:
                    deleteRule();
                    break;

                case 6:
                    checkTraffic();
                    break;

                case 7:
                    cout << "Program closed!\n";
                    break;
            }

        } while (choice != 7);
    }
};