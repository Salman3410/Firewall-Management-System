
#pragma once

#include <iostream>
#include <string>

#include "AllowRule.cpp"
#include "BlockRule.cpp"

using namespace std;

class FirewallManager
{
private:

    static const int MAX_RULES = 100;

    FirewallRule* rules[MAX_RULES];

    int count;

    int searchID(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (rules[i]->getId() == id)
            {
                return i;
            }
        }

        return -1;
    }

    int searchIP(string ip)
    {
        for (int i = 0; i < count; i++)
        {
            if (rules[i]->getIpAddress() == ip)
            {
                return i;
            }
        }

        return -1;
    }

public:

    FirewallManager()
    {
        count = 0;

        for (int i = 0; i < MAX_RULES; i++)
        {
            rules[i] = nullptr;
        }
    }

    ~FirewallManager()
    {
        for (int i = 0; i < count; i++)
        {
            delete rules[i];
        }
    }

    void addRule()
    {
        if (count >= MAX_RULES)
        {
            cout << "Storage is full!\n";
            return;
        }

        int id, port, choice;
        string ip, protocol;

        cout << "Enter Rule ID: ";
        cin >> id;

        cout << "Enter IP Address: ";
        cin >> ip;

        cout << "Enter Port: ";
        cin >> port;

        cout << "Enter Protocol: ";
        cin >> protocol;

        cout << "\n1. ALLOW";
        cout << "\n2. BLOCK";
        cout << "\nChoose Action: ";
        cin >> choice;

        FirewallRule* newRule = nullptr;

        if (choice == 1)
        {
            newRule = new AllowRule(
                id, ip, port, protocol
            );
        }
        else if (choice == 2)
        {
            newRule = new BlockRule(
                id, ip, port, protocol
            );
        }
        else
        {
            cout << "Invalid choice!\n";
            return;
        }

        rules[count] = newRule;

        count++;

        cout << "Rule added successfully!\n";
    }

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

    void searchRule()
    {
        int choice;
        int index = -1;

        cout << "\n1. Search by ID";
        cout << "\n2. Search by IP";
        cout << "\nEnter choice: ";

        cin >> choice;

        if (choice == 1)
        {
            int id;

            cout << "Enter Rule ID: ";
            cin >> id;

            index = searchID(id);
        }
        else if (choice == 2)
        {
            string ip;

            cout << "Enter IP Address: ";
            cin >> ip;

            index = searchIP(ip);
        }
        else
        {
            cout << "Invalid choice!\n";
            return;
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

    void updateRule()
    {
        int id, port, choice;
        string ip, protocol;

        cout << "Enter Rule ID to update: ";
        cin >> id;

        int index = searchID(id);

        if (index == -1)
        {
            cout << "Rule not found!\n";
            return;
        }

        cout << "Enter New IP: ";
        cin >> ip;

        cout << "Enter New Port: ";
        cin >> port;

        cout << "Enter New Protocol: ";
        cin >> protocol;

        cout << "\n1. ALLOW";
        cout << "\n2. BLOCK";
        cout << "\nChoose Action: ";

        cin >> choice;

        FirewallRule* updatedRule = nullptr;

        if (choice == 1)
        {
            updatedRule = new AllowRule(
                id, ip, port, protocol
            );
        }
        else if (choice == 2)
        {
            updatedRule = new BlockRule(
                id, ip, port, protocol
            );
        }
        else
        {
            cout << "Invalid choice!\n";
            return;
        }

        delete rules[index];

        rules[index] = updatedRule;

        cout << "Rule updated successfully!\n";
    }

    void deleteRule()
    {
        int id;

        cout << "Enter Rule ID to delete: ";
        cin >> id;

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

    void checkTraffic()
    {
        string ip, protocol;
        int port;

        cout << "Enter IP Address: ";
        cin >> ip;

        cout << "Enter Port: ";
        cin >> port;

        cout << "Enter Protocol: ";
        cin >> protocol;

        for (int i = 0; i < count; i++)
        {
            if (rules[i]->matchesTraffic(
                ip, port, protocol))
            {
                cout << "\nDecision: "
                     << rules[i]->getAction()
                     << endl;

                return;
            }
        }

        cout << "No matching rule found!\n";
    }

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

            cout << "\n\nEnter Choice: ";
            cin >> choice;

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

                default:
                    cout << "Invalid choice!\n";
            }

        } while (choice != 7);
    }
};
