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

    enum class InputStatus
    {
        Success,
        Back,
        EndOfInput
    };

    FirewallRule* rules[MAX_RULES];
    int count;
    FileHandler fileHandler;

    // GO BACK OPTION
    void showBackOption() const
    {
        FMSColor::printOption(0, "Go Back to Main Menu");
    }

    // SEARCH METHODS
    int searchID(int id) const
    {
        for (int i = 0; i < count; i++)
            if (rules[i]->getId() == id)
                return i;

        return -1;
    }

    int searchIP(const string& ip) const
    {
        for (int i = 0; i < count; i++)
            if (rules[i]->getIpAddress() == ip)
                return i;

        return -1;
    }

    // INPUT VALIDATION
    InputStatus readInteger(
        const string& message, int min, int max,
        int& value, bool allowBack = false
    )
    {
        while (true)
        {
            FMSColor::printPrompt(message);

            string input;
            if (!getline(cin, input))
                return InputStatus::EndOfInput;

            stringstream ss(input);
            int number;
            char extra;

            if (!(ss >> number) || (ss >> extra))
            {
                FMSColor::printError("Invalid input! Please try again.");
                continue;
            }

            if (allowBack && number == 0)
            {
                FMSColor::printInfo("Going back...");
                return InputStatus::Back;
            }

            if (number >= min && number <= max)
            {
                value = number;
                return InputStatus::Success;
            }

            FMSColor::printError("Invalid input! Please try again.");
        }
    }

    InputStatus readText(const string& message, string& value)
    {
        while (true)
        {
            FMSColor::printPrompt(message);

            if (!getline(cin, value))
                return InputStatus::EndOfInput;

            size_t first = value.find_first_not_of(" \t\r\n");

            if (first == string::npos)
            {
                FMSColor::printError("Input cannot be empty!");
                continue;
            }

            size_t last = value.find_last_not_of(" \t\r\n");
            value = value.substr(first, last - first + 1);

            if (value == "0")
            {
                FMSColor::printInfo("Going back...");
                return InputStatus::Back;
            }

            return InputStatus::Success;
        }
    }

    InputStatus readIP(const string& message, string& ip)
    {
        while (true)
        {
            InputStatus status = readText(message, ip);

            if (status != InputStatus::Success)
                return status;

            if (FirewallRule::isValidIPv4(ip))
                return InputStatus::Success;

            FMSColor::printError("Invalid IPv4 address!");
        }
    }

    InputStatus readProtocol(const string& message, string& protocol)
    {
        while (true)
        {
            InputStatus status = readText(message, protocol);

            if (status != InputStatus::Success)
                return status;

            protocol = FirewallRule::normalize(protocol);

            if (FirewallRule::isValidProtocol(protocol))
                return InputStatus::Success;

            FMSColor::printError("Invalid protocol! Use TCP or UDP.");
        }
    }

    InputStatus readAction(const string& message, string& action)
    {
        int choice;

        cout << '\n';
        FMSColor::printOption(0, "Go Back");
        FMSColor::printOption(1, "ALLOW");
        FMSColor::printOption(2, "BLOCK");

        InputStatus status = readInteger(message, 1, 2, choice, true);

        if (status != InputStatus::Success)
            return status;

        action = (choice == 1) ? "ALLOW" : "BLOCK";
        return InputStatus::Success;
    }

    InputStatus readRuleDetails(
        const string& label, string& ip, int& port,
        string& protocol, string& action
    )
    {
        InputStatus status;

        status = readIP(label + " IP Address (0 to go back): ", ip);
        if (status != InputStatus::Success)
            return status;

        status = readInteger(
            label + " Port (1-65535, 0 to go back): ",
            1, 65535, port, true
        );
        if (status != InputStatus::Success)
            return status;

        status = readProtocol(
            label + " Protocol (TCP/UDP, 0 to go back): ",
            protocol
        );
        if (status != InputStatus::Success)
            return status;

        return readAction("Choice (0 to go back): ", action);
    }

    // RULE CREATION
    FirewallRule* makeRule(
        int id, const string& ip, int port,
        const string& protocol, const string& action
    ) const
    {
        if (action == "ALLOW")
            return new AllowRule(id, ip, port, protocol);

        return new BlockRule(id, ip, port, protocol);
    }

    // RULE VALIDATION
    bool validateRule(
        FirewallRule* newRule, int ignoreIndex, string& reason
    ) const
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
    bool loadFromFile()
    {
        FirewallRule savedRules[MAX_RULES];
        int savedCount = fileHandler.loadRules(savedRules, MAX_RULES);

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
                rules[count++] = rule;
            else
            {
                FMSColor::printWarning("Saved rule skipped: " + reason);
                delete rule;
            }
        }

        return true;
    }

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
            FMSColor::printInfo(
                "Loaded " + to_string(count) +
                " saved firewall rule(s)."
            );
        }
    }

    // DESTRUCTOR
    ~FirewallManager()
    {
        for (int i = 0; i < count; i++)
            delete rules[i];
    }

    // ADD RULE
    void addRule()
    {
        FMSColor::printModuleHeader(
            "RULE MANAGEMENT", "ADD FIREWALL RULE"
        );

        showBackOption();

        if (count >= MAX_RULES)
        {
            FMSColor::printError("Rule storage is full!");
            return;
        }

        int id, port;
        string ip, protocol, action;

        // Check ID before collecting other details
        while (true)
        {
            InputStatus status = readInteger(
                "Enter Rule ID (0 to go back): ",
                1, 2147483647, id, true
            );

            if (status != InputStatus::Success)
                return;

            if (searchID(id) == -1)
                break;

            FMSColor::printError("Rule ID already exists! Try again.");
        }

        if (readRuleDetails("Enter", ip, port, protocol, action)
            != InputStatus::Success)
            return;

        FirewallRule* rule = makeRule(id, ip, port, protocol, action);
        string reason;

        if (!validateRule(rule, -1, reason))
        {
            FMSColor::printError("Rule rejected: " + reason);
            delete rule;
            return;
        }

        rules[count++] = rule;

        if (!saveToFile())
        {
            rules[--count] = nullptr;
            delete rule;
            FMSColor::printError("Saving failed! Rule was not added.");
            return;
        }

        if (!fileHandler.logRuleActivity(*rule, "ADDED"))
            FMSColor::printWarning("Rule saved, but activity log failed.");

        FMSColor::printSuccess("Rule added successfully!");
    }

    // DISPLAY RULES
    void displayRules() const
    {
        FMSColor::printModuleHeader(
            "RULE DATABASE", "SAVED FIREWALL RULES"
        );

        if (count == 0)
        {
            FMSColor::printWarning("No firewall rules available.");
            return;
        }

        for (int i = 0; i < count; i++)
            rules[i]->display();
    }

    // SEARCH RULE - CONTINUOUS SEARCH
    void searchRule()
    {
        int choice;

        while (true)
        {
            FMSColor::printModuleHeader(
                "SEARCH MODULE", "SEARCH FIREWALL RULE"
            );

            FMSColor::printOption(0, "Go Back to Main Menu");
            FMSColor::printOption(1, "Search by ID");
            FMSColor::printOption(2, "Search by IP");

            InputStatus status = readInteger(
                "Choice (0 to go back): ", 1, 2, choice, true
            );

            if (status != InputStatus::Success)
                return;

            int index = -1;

            if (choice == 1)
            {
                int id;

                status = readInteger(
                    "Enter Rule ID (0 to go back): ",
                    1, 2147483647, id, true
                );

                if (status == InputStatus::Back)
                    continue;

                if (status == InputStatus::EndOfInput)
                    return;

                index = searchID(id);
            }
            else
            {
                string ip;

                status = readIP(
                    "Enter IP Address (0 to go back): ", ip
                );

                if (status == InputStatus::Back)
                    continue;

                if (status == InputStatus::EndOfInput)
                    return;

                index = searchIP(ip);
            }

            if (index == -1)
                FMSColor::printError("Rule not found.");
            else
            {
                FMSColor::printSuccess("Rule found!");
                rules[index]->display();
            }

            FMSColor::printInfo("Ready for another search.");
        }
    }

    // UPDATE RULE
    void updateRule()
    {
        FMSColor::printModuleHeader(
            "RULE MANAGEMENT", "UPDATE FIREWALL RULE"
        );

        showBackOption();

        int id, port;

        InputStatus status = readInteger(
            "Enter Rule ID to update (0 to go back): ",
            1, 2147483647, id, true
        );

        if (status != InputStatus::Success)
            return;

        int index = searchID(id);

        if (index == -1)
        {
            FMSColor::printError("Rule not found.");
            return;
        }

        string ip, protocol, action;

        if (readRuleDetails("Enter New", ip, port, protocol, action)
            != InputStatus::Success)
            return;

        FirewallRule* updatedRule = makeRule(
            id, ip, port, protocol, action
        );

        string reason;

        if (!validateRule(updatedRule, index, reason))
        {
            FMSColor::printError("Update rejected: " + reason);
            delete updatedRule;
            return;
        }

        FirewallRule* oldRule = rules[index];
        rules[index] = updatedRule;

        if (!saveToFile())
        {
            rules[index] = oldRule;
            delete updatedRule;
            FMSColor::printError("Update cancelled because saving failed.");
            return;
        }

        if (!fileHandler.logRuleActivity(*updatedRule, "UPDATED"))
            FMSColor::printWarning("Rule updated, but activity log failed.");

        delete oldRule;
        FMSColor::printSuccess("Rule updated successfully!");
    }

    // DELETE RULE
    void deleteRule()
    {
        FMSColor::printModuleHeader(
            "RULE MANAGEMENT", "DELETE FIREWALL RULE"
        );

        showBackOption();

        int id;

        InputStatus status = readInteger(
            "Enter Rule ID to delete (0 to go back): ",
            1, 2147483647, id, true
        );

        if (status != InputStatus::Success)
            return;

        int index = searchID(id);

        if (index == -1)
        {
            FMSColor::printError("Rule not found.");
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

            FMSColor::printError("Delete cancelled because saving failed.");
            return;
        }

        if (!fileHandler.logRuleActivity(*deletedRule, "DELETED"))
            FMSColor::printWarning("Rule deleted, but activity log failed.");

        delete deletedRule;
        FMSColor::printSuccess("Rule deleted successfully!");
    }

    // CHECK NETWORK TRAFFIC
    void checkTraffic()
    {
        FMSColor::printModuleHeader(
            "TRAFFIC ANALYSIS", "NETWORK TRAFFIC INSPECTION"
        );

        showBackOption();

        string ip, protocol;
        int port;

        InputStatus status = readIP(
            "Enter IP Address (0 to go back): ", ip
        );

        if (status != InputStatus::Success)
            return;

        status = readInteger(
            "Enter Destination Port (0 to go back): ",
            1, 65535, port, true
        );

        if (status != InputStatus::Success)
            return;

        status = readProtocol(
            "Enter Protocol (TCP/UDP, 0 to go back): ",
            protocol
        );

        if (status != InputStatus::Success)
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
            cout << FMSColor::GREEN << "[+] ALLOW";
        else
            cout << FMSColor::RED << "[-] BLOCK";

        cout << FMSColor::RESET << endl;

        cout << FMSColor::CYAN << "Reason     : "
             << FMSColor::WHITE << reason
             << FMSColor::RESET << endl;

        if (!fileHandler.logTraffic(
                ip, port, protocol, decision, reason))
            FMSColor::printWarning("Traffic checked, but logging failed.");
    }

    // VIEW ACTIVITY LOG
    void viewActivityLog()
    {
        FMSColor::printModuleHeader(
            "SYSTEM HISTORY", "ACTIVITY LOG"
        );

        fileHandler.showLog();
    }

    // MAIN MENU
    void menu()
    {
        int choice;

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
            FMSColor::printMainHeader();

            for (int i = 0; i < 8; i++)
                FMSColor::printOption(i + 1, options[i]);

            FMSColor::printDivider();

            InputStatus status = readInteger(
                "FMS > Enter your choice (1-8): ",
                1, 8, choice
            );

            if (status != InputStatus::Success)
                break;

            switch (choice)
            {
                case 1: addRule(); break;
                case 2: displayRules(); break;
                case 3: searchRule(); break;
                case 4: updateRule(); break;
                case 5: deleteRule(); break;
                case 6: checkTraffic(); break;
                case 7: viewActivityLog(); break;

                case 8:
                    FMSColor::printInfo(
                        "Exiting Firewall Management System..."
                    );
                    break;
            }

        } while (choice != 8);
    }
};
