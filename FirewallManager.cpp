#pragma once
#include <iostream>
#include <sstream>
#include <string>
#include "TerminalColors.h"
#include "AllowRule.cpp"
#include "BlockRule.cpp"
#include "FileHandler.cpp"
using namespace std;

class FirewallManager
{
private:

    static const int MAX_RULES = 100;

    FirewallRule* rules[MAX_RULES];
    int count;

    FileHandler fileHandler;

    // TERMINAL OUTPUT HELPERS
    void showSuccess(const string& message) const
    {
        cout << FMSColor::GREEN
             << "[+] " << message
             << FMSColor::RESET << endl;
    }

    void showError(const string& message) const
    {
        cout << FMSColor::RED
             << "[-] " << message
             << FMSColor::RESET << endl;
    }

    void showWarning(const string& message) const
    {
        cout << FMSColor::YELLOW
             << "[!] " << message
             << FMSColor::RESET << endl;
    }

    void showInfo(const string& message) const
    {
        cout << FMSColor::CYAN
             << "[*] " << message
             << FMSColor::RESET << endl;
    }

    void printSection(const string& title) const
    {
        cout << "\n"
             << FMSColor::CYAN
             << "========================================\n"
             << "          " << title << "\n"
             << "========================================\n"
             << FMSColor::RESET;
    }

    // SEARCH METHODS
    // Search by ID
    int searchID(int id) const
    {
        for (int i = 0; i < count; i++)
        {
            if (rules[i]->getId() == id)
                return i;
        }

        return -1;
    }

    // Search by IP
    int searchIP(const string& ip) const
    {
        for (int i = 0; i < count; i++)
        {
            if (rules[i]->getIpAddress() == ip)
                return i;
        }

        return -1;
    }

    // INPUT VALIDATION
    // Validate integer input
    bool readInteger(const string& message,
                     int min, int max, int& value)
    {
        while (true)
        {
            // All integer input prompts are WHITE
            FMSColor::printPrompt(message);

            string input;

            if (!getline(cin, input))
                return false;

            stringstream ss(input);
            int number;
            char extra;

            if ((ss >> number) && !(ss >> extra) &&
                number >= min && number <= max)
            {
                value = number;
                return true;
            }

            showError("Invalid input! Please try again.");
        }
    }

    // Validate text input
    bool readText(const string& message, string& value)
    {
        while (true)
        {
            // All text input prompts are WHITE
            FMSColor::printPrompt(message);

            if (!getline(cin, value))
                return false;

            size_t first =
                value.find_first_not_of(" \t\r\n");

            if (first == string::npos)
            {
                showError("Input cannot be empty!");
                continue;
            }

            size_t last =
                value.find_last_not_of(" \t\r\n");

            value = value.substr(first, last - first + 1);

            return true;
        }
    }

    // Validate IP address
    bool readIP(const string& message, string& ip)
    {
        while (true)
        {
            if (!readText(message, ip))
                return false;

            if (FirewallRule::isValidIPv4(ip))
                return true;

            showError("Invalid IPv4 address!");
        }
    }

    // Validate protocol
    bool readProtocol(const string& message, string& protocol)
    {
        while (true)
        {
            if (!readText(message, protocol))
                return false;

            protocol = FirewallRule::normalize(protocol);

            if (FirewallRule::isValidProtocol(protocol))
                return true;

            showError("Invalid protocol! Use TCP or UDP.");
        }
    }

    // Select firewall action
    bool readAction(const string& message, string& action)
    {
        int choice;

        cout << "\n";

        // Cyan numbers + white descriptions
        FMSColor::printOption(1, "ALLOW");
        FMSColor::printOption(2, "BLOCK");

        if (!readInteger(message, 1, 2, choice))
            return false;

        action = (choice == 1) ? "ALLOW" : "BLOCK";

        return true;
    }

    // Read all rule details (used by Add and Update)
    bool readRuleDetails(const string& label,
                         string& ip, int& port,
                         string& protocol, string& action)
    {
        return readIP(label + " IP Address: ", ip) &&
               readInteger(label + " Port (1-65535): ",
                           1, 65535, port) &&
               readProtocol(label + " Protocol (TCP/UDP): ",
                            protocol) &&
               readAction("Choice: ", action);
    }

    // RULE CREATION
    // Create AllowRule or BlockRule
    FirewallRule* makeRule(int id, const string& ip,
                           int port, const string& protocol,
                           const string& action) const
    {
        if (action == "ALLOW")
            return new AllowRule(id, ip, port, protocol);

        return new BlockRule(id, ip, port, protocol);
    }

    // Validate firewall rule and check conflicts
    bool validateRule(FirewallRule* newRule,
                      int ignoreIndex, string& reason) const
    {
        if (newRule == nullptr || !newRule->isValid(reason))
            return false;

        for (int i = 0; i < count; i++)
        {
            if (i == ignoreIndex)
                continue;

            if (rules[i]->getId() == newRule->getId())
            {
                reason = "Rule ID already exists!";
                return false;
            }

            bool sameTraffic =
                rules[i]->getIpAddress() == newRule->getIpAddress() &&
                rules[i]->getPort() == newRule->getPort() &&
                rules[i]->getProtocol() == newRule->getProtocol();

            if (sameTraffic)
            {
                reason = (rules[i]->getAction() == newRule->getAction())
                    ? "Duplicate rule detected!"
                    : "Conflicting ALLOW/BLOCK rule detected!";

                return false;
            }
        }

        reason = "Rule validation successful!";
        return true;
    }

    // FILE HANDLING
    // Load rules from file
    bool loadFromFile()
    {
        FirewallRule savedRules[MAX_RULES];

        int savedCount =
            fileHandler.loadRules(savedRules, MAX_RULES);

        if (savedCount < 0)
            return false;

        for (int i = 0; i < savedCount; i++)
        {
            FirewallRule* rule = makeRule(
                savedRules[i].getId(),
                savedRules[i].getIpAddress(),
                savedRules[i].getPort(),
                savedRules[i].getProtocol(),
                savedRules[i].getAction()
            );

            string reason;

            if (validateRule(rule, -1, reason))
            {
                rules[count++] = rule;
            }
            else
            {
                showWarning("Saved rule skipped: " + reason);
                delete rule;
            }
        }

        return true;
    }

    // Save current rules to file
    bool saveToFile()
    {
        FirewallRule savedRules[MAX_RULES];

        for (int i = 0; i < count; i++)
            savedRules[i] = *rules[i];

        return fileHandler.saveRules(savedRules, count);
    }

public:

    // CONSTRUCTOR
    FirewallManager()
        : count(0),
          fileHandler("firewall.txt", "activity_log.txt")
    {
        for (int i = 0; i < MAX_RULES; i++)
            rules[i] = nullptr;

        if (loadFromFile())
        {
            showInfo(
                "Loaded " + to_string(count) +
                " saved firewall rule(s)."
            );
        }
    }

    // Destructor
    ~FirewallManager()
    {
        for (int i = 0; i < count; i++)
            delete rules[i];
    }

    // ADD RULE
    void addRule()
    {
        printSection("ADD FIREWALL RULE");

        if (count >= MAX_RULES)
        {
            showError("Rule storage is full!");
            return;
        }

        int id, port;
        string ip, protocol, action;

        // Check Rule ID before asking for other details
        while (true)
        {
            if (!readInteger("Enter Rule ID: ",
                             1, 2147483647, id))
                return;

            if (searchID(id) == -1)
            {
                break;
            }

            showError("Rule ID already exists! Try again.");
        }

        // Ask for remaining details only after a unique ID
        if (!readRuleDetails("Enter", ip, port, protocol, action))
            return;

        FirewallRule* rule = makeRule(
            id, ip, port, protocol, action
        );

        string reason;

        // Final validation
        if (!validateRule(rule, -1, reason))
        {
            showError("Rule rejected: " + reason);
            delete rule;
            return;
        }

        rules[count++] = rule;

        if (!saveToFile())
        {
            rules[--count] = nullptr;
            delete rule;

            showError("Saving failed! Rule was not added.");
            return;
        }

        if (!fileHandler.logRuleActivity(*rule, "ADDED"))
            showWarning("Rule saved, but activity log failed.");

        showSuccess("Rule added successfully!");
    }
    
    // DISPLAY RULES
    void displayRules() const
    {
        printSection("SAVED FIREWALL RULES");

        if (count == 0)
        {
            showWarning("No firewall rules available.");
            return;
        }

        for (int i = 0; i < count; i++)
            rules[i]->display();
    }

    // SEARCH RULE
    void searchRule()
    {
        printSection("SEARCH FIREWALL RULE");

        int choice, index = -1;

        // Cyan numbers + white descriptions
        FMSColor::printOption(1, "Search by ID");
        FMSColor::printOption(2, "Search by IP");

        if (!readInteger("Choice: ", 1, 2, choice))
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

            if (!readIP("Enter IP Address: ", ip))
                return;

            index = searchIP(ip);
        }

        if (index == -1)
        {
            showError("Rule not found.");
        }
        else
        {
            showSuccess("Rule found!");
            rules[index]->display();
        }
    }

    // UPDATE RULE
    void updateRule()
    {
        printSection("UPDATE FIREWALL RULE");

        int id, port;

        if (!readInteger("Enter Rule ID to update: ",
                         1, 2147483647, id))
            return;

        int index = searchID(id);

        if (index == -1)
        {
            showError("Rule not found.");
            return;
        }

        string ip, protocol, action;

        if (!readRuleDetails("Enter New", ip, port, protocol, action))
            return;

        FirewallRule* updatedRule = makeRule(
            id, ip, port, protocol, action
        );

        string reason;

        if (!validateRule(updatedRule, index, reason))
        {
            showError("Update rejected: " + reason);
            delete updatedRule;
            return;
        }

        FirewallRule* oldRule = rules[index];
        rules[index] = updatedRule;

        if (!saveToFile())
        {
            rules[index] = oldRule;
            delete updatedRule;

            showError("Update cancelled because saving failed.");
            return;
        }

        if (!fileHandler.logRuleActivity(*updatedRule, "UPDATED"))
            showWarning("Rule updated, but activity log failed.");

        delete oldRule;

        showSuccess("Rule updated successfully!");
    }

    // DELETE RULE
    void deleteRule()
    {
        printSection("DELETE FIREWALL RULE");

        int id;

        if (!readInteger("Enter Rule ID to delete: ",
                         1, 2147483647, id))
            return;

        int index = searchID(id);

        if (index == -1)
        {
            showError("Rule not found.");
            return;
        }

        FirewallRule* deletedRule = rules[index];

        for (int i = index; i < count - 1; i++)
            rules[i] = rules[i + 1];

        rules[--count] = nullptr;

        if (!saveToFile())
        {
            for (int i = count; i > index; i--)
                rules[i] = rules[i - 1];

            rules[index] = deletedRule;
            count++;

            showError("Delete cancelled because saving failed.");
            return;
        }

        if (!fileHandler.logRuleActivity(*deletedRule, "DELETED"))
            showWarning("Rule deleted, but activity log failed.");

        delete deletedRule;

        showSuccess("Rule deleted successfully!");
    }

    // CHECK NETWORK TRAFFIC
    void checkTraffic()
    {
        printSection("NETWORK TRAFFIC INSPECTION");

        string ip, protocol;
        int port;

        if (!readIP("Enter IP Address: ", ip) ||
            !readInteger("Enter Destination Port: ",
                         1, 65535, port) ||
            !readProtocol("Enter Protocol (TCP/UDP): ", protocol))
            return;

        bool allowFound = false;
        bool blockFound = false;

        for (int i = 0; i < count; i++)
        {
            if (rules[i]->matchesTraffic(ip, port, protocol))
            {
                if (rules[i]->getAction() == "BLOCK")
                {
                    blockFound = true;
                    break;
                }

                allowFound = true;
            }
        }

        string decision =
            (blockFound || !allowFound) ? "BLOCK" : "ALLOW";

        string reason = blockFound
            ? "Matching BLOCK rule has priority."
            : allowFound
                ? "Matching ALLOW rule found."
                : "Default deny policy: no matching ALLOW rule.";

        cout << "\n"
             << FMSColor::CYAN
             << "========== TRAFFIC DECISION ==========\n"
             << FMSColor::RESET;

        cout << FMSColor::CYAN << "IP Address : "
             << FMSColor::WHITE << ip << endl;

        cout << FMSColor::CYAN << "Port       : "
             << FMSColor::WHITE << port << endl;

        cout << FMSColor::CYAN << "Protocol   : "
             << FMSColor::WHITE << protocol << endl;

        cout << FMSColor::CYAN << "Decision   : ";

        if (decision == "ALLOW")
        {
            cout << FMSColor::GREEN
                 << "[+] ALLOW";
        }
        else
        {
            cout << FMSColor::RED
                 << "[-] BLOCK";
        }

        cout << FMSColor::RESET << endl;

        cout << FMSColor::CYAN << "Reason     : "
             << FMSColor::WHITE << reason
             << FMSColor::RESET << endl;

        if (!fileHandler.logTraffic(
                ip, port, protocol, decision, reason))
        {
            showWarning("Traffic checked, but logging failed.");
        }
    }

    // VIEW ACTIVITY LOG
    void viewActivityLog()
    {
        printSection("ACTIVITY HISTORY");
        fileHandler.showLog();
    }

    // INTERACTIVE MENU
    void menu()
    {
        int choice = 0;

        const string options[] = {
            "Add Firewall Rule",
            "Display All Rules",
            "Search Rule",
            "Update Rule",
            "Delete Rule",
            "Check Network Traffic",
            "View Activity Log",
            "Exit"
        };

        do
        {
            printSection("MAIN MENU");

            // Same styling across every numbered menu
            for (int i = 0; i < 8; i++)
            {
                FMSColor::printOption(i + 1, options[i]);
            }

            cout << FMSColor::CYAN
                 << "----------------------------------------\n"
                 << FMSColor::RESET;

            if (!readInteger(
                    "FMS > Enter your choice (1-8): ",
                    1, 8, choice))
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
                    viewActivityLog();
                    break;

                case 8:
                    showInfo("Exiting Firewall Management System...");
                    break;
            }

        } while (choice != 8);
    }
};
