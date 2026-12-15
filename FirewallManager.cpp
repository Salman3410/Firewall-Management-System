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

    // INPUT STATUS
    enum class InputStatus
    {
        Success,
        Back,
        EndOfInput
    };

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

    // DISPLAY GO BACK OPTION
    void showBackOption() const
    {
        FMSColor::printOption(0, "Go Back to Main Menu");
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
    InputStatus readInteger(
        const string& message,
        int min, int max, int& value,
        bool allowBack = false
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
                showError("Invalid input! Please try again.");
                continue;
            }

            // Check Go Back
            if (allowBack && number == 0)
            {
                showInfo("Going back...");
                return InputStatus::Back;
            }

            if (number >= min && number <= max)
            {
                value = number;
                return InputStatus::Success;
            }

            showError("Invalid input! Please try again.");
        }
    }

    // Validate text input
    InputStatus readText(
        const string& message,
        string& value
    )
    {
        while (true)
        {
            FMSColor::printPrompt(message);

            if (!getline(cin, value))
                return InputStatus::EndOfInput;

            // Remove leading and trailing spaces
            size_t first =
                value.find_first_not_of(" \t\r\n");

            if (first == string::npos)
            {
                showError("Input cannot be empty!");
                continue;
            }

            size_t last =
                value.find_last_not_of(" \t\r\n");

            value = value.substr(
                first, last - first + 1
            );

            // Check Go Back
            if (value == "0")
            {
                showInfo("Going back...");
                return InputStatus::Back;
            }

            return InputStatus::Success;
        }
    }

    // Validate IP address
    InputStatus readIP(
        const string& message,
        string& ip
    )
    {
        while (true)
        {
            InputStatus status = readText(message, ip);

            if (status != InputStatus::Success)
                return status;

            if (FirewallRule::isValidIPv4(ip))
                return InputStatus::Success;

            showError("Invalid IPv4 address!");
        }
    }

    // Validate protocol
    InputStatus readProtocol(
        const string& message,
        string& protocol
    )
    {
        while (true)
        {
            InputStatus status =
                readText(message, protocol);

            if (status != InputStatus::Success)
                return status;

            protocol = FirewallRule::normalize(protocol);

            if (FirewallRule::isValidProtocol(protocol))
                return InputStatus::Success;

            showError("Invalid protocol! Use TCP or UDP.");
        }
    }

    // Select firewall action
    InputStatus readAction(
        const string& message,
        string& action
    )
    {
        int choice;

        cout << "\n";

        FMSColor::printOption(0, "Go Back");
        FMSColor::printOption(1, "ALLOW");
        FMSColor::printOption(2, "BLOCK");

        InputStatus status = readInteger(
            message, 1, 2, choice, true
        );

        if (status != InputStatus::Success)
            return status;

        action = (choice == 1) ? "ALLOW" : "BLOCK";

        return InputStatus::Success;
    }

    // Read all rule details (used by Add and Update)
    InputStatus readRuleDetails(
        const string& label,
        string& ip, int& port,
        string& protocol, string& action
    )
    {
        InputStatus status;

        // Read IP
        status = readIP(
            label + " IP Address (0 to go back): ",
            ip
        );

        if (status != InputStatus::Success)
            return status;

        // Read Port
        status = readInteger(
            label + " Port (1-65535, 0 to go back): ",
            1, 65535, port, true
        );

        if (status != InputStatus::Success)
            return status;

        // Read Protocol
        status = readProtocol(
            label + " Protocol (TCP/UDP, 0 to go back): ",
            protocol
        );

        if (status != InputStatus::Success)
            return status;

        // Read Action
        status = readAction(
            "Choice (0 to go back): ",
            action
        );

        return status;
    }

    // RULE CREATION

    // Create AllowRule or BlockRule
    FirewallRule* makeRule(
        int id,
        const string& ip,
        int port,
        const string& protocol,
        const string& action
    ) const
    {
        if (action == "ALLOW")
            return new AllowRule(id, ip, port, protocol);

        return new BlockRule(id, ip, port, protocol);
    }

    // Validate firewall rule and check conflicts
    bool validateRule(
        FirewallRule* newRule,
        int ignoreIndex,
        string& reason
    ) const
    {
        if (newRule == nullptr || !newRule->isValid(reason))
            return false;

        for (int i = 0; i < count; i++)
        {
            if (i == ignoreIndex)
                continue;

            // Check duplicate ID
            if (rules[i]->getId() == newRule->getId())
            {
                reason = "Rule ID already exists!";
                return false;
            }

            // Check same traffic details
            bool sameTraffic =
                rules[i]->getIpAddress() == newRule->getIpAddress() &&
                rules[i]->getPort() == newRule->getPort() &&
                rules[i]->getProtocol() == newRule->getProtocol();

            if (sameTraffic)
            {
                reason =
                    (rules[i]->getAction() == newRule->getAction())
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

    // DESTRUCTOR
    ~FirewallManager()
    {
        for (int i = 0; i < count; i++)
            delete rules[i];
    }

    // ADD RULE
    void addRule()
    {
        printSection("ADD FIREWALL RULE");
        showBackOption();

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
            InputStatus status = readInteger(
                "Enter Rule ID (0 to go back): ",
                1, 2147483647, id, true
            );

            if (status != InputStatus::Success)
                return;

            if (searchID(id) == -1)
                break;

            showError("Rule ID already exists! Try again.");
        }

        // Read remaining details
        InputStatus status = readRuleDetails(
            "Enter", ip, port, protocol, action
        );

        if (status != InputStatus::Success)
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
        int choice, index = -1;

        // Repeat Search Options when user goes one step back
        while (true)
        {
            printSection("SEARCH FIREWALL RULE");

            FMSColor::printOption(0, "Go Back");
            FMSColor::printOption(1, "Search by ID");
            FMSColor::printOption(2, "Search by IP");

            InputStatus status = readInteger(
                "Choice (0 to go back): ",
                1, 2, choice, true
            );

            // 0 at Search Options = Main Menu
            if (status == InputStatus::Back)
                return;

            if (status == InputStatus::EndOfInput)
                return;

            // SEARCH BY ID
            if (choice == 1)
            {
                int id;

                status = readInteger(
                    "Enter Rule ID (0 to go back): ",
                    1, 2147483647, id, true
                );

                // 0 at ID prompt = Search Options
                if (status == InputStatus::Back)
                    continue;

                if (status == InputStatus::EndOfInput)
                    return;

                index = searchID(id);
            }

            // SEARCH BY IP
            else if (choice == 2)
            {
                string ip;

                status = readIP(
                    "Enter IP Address (0 to go back): ",
                    ip
                );

                // 0 at IP prompt = Search Options
                if (status == InputStatus::Back)
                    continue;

                if (status == InputStatus::EndOfInput)
                    return;

                index = searchIP(ip);
            }

            // DISPLAY SEARCH RESULT
            if (index == -1)
            {
                showError("Rule not found.");
            }
            else
            {
                showSuccess("Rule found!");
                rules[index]->display();
            }

            showInfo("Again, Search");
        }
    }

    // UPDATE RULE
    void updateRule()
    {
        printSection("UPDATE FIREWALL RULE");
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
            showError("Rule not found.");
            return;
        }

        string ip, protocol, action;

        status = readRuleDetails(
            "Enter New", ip, port, protocol, action
        );

        if (status != InputStatus::Success)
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
        showBackOption();

        string ip, protocol;
        int port;

        InputStatus status;

        // Read IP
        status = readIP(
            "Enter IP Address (0 to go back): ",
            ip
        );

        if (status != InputStatus::Success)
            return;

        // Read Port
        status = readInteger(
            "Enter Destination Port (0 to go back): ",
            1, 65535, port, true
        );

        if (status != InputStatus::Success)
            return;

        // Read Protocol
        status = readProtocol(
            "Enter Protocol (TCP/UDP, 0 to go back): ",
            protocol
        );

        if (status != InputStatus::Success)
            return;

        bool allowFound = false;
        bool blockFound = false;

        // Check matching rules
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

        // Determine decision
        string decision =
            (blockFound || !allowFound) ? "BLOCK" : "ALLOW";

        string reason = blockFound
            ? "Matching BLOCK rule has priority."
            : allowFound
                ? "Matching ALLOW rule found."
                : "Default deny policy: no matching ALLOW rule.";

        // Display traffic decision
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

        // Log traffic decision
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

            InputStatus status = readInteger(
                "FMS > Enter your choice (1-8): ",
                1, 8, choice
            );

            if (status != InputStatus::Success)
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
                    showInfo(
                        "Exiting Firewall Management System..."
                    );
                    break;
            }

        } while (choice != 8);
    }
};
