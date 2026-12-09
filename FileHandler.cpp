
#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <sstream>

#include "FirewallRule.cpp"

using namespace std;

class FileHandler
{
private:

    string rulesFile;
    string logFile;

public:

    // Constructor
    FileHandler(const string& ruleFile = "firewall.txt",
                const string& logFile = "activity_log.txt")
    {
        this->rulesFile = ruleFile;
        this->logFile = logFile;

        ofstream ruleOut(rulesFile, ios::app);
        ofstream logOut(logFile, ios::app);
    }

    // Load Rules
    int loadRules(FirewallRule rules[], int maxRules)
    {
        if (maxRules <= 0)
        {
            return 0;
        }

        ifstream in(rulesFile);

        if (!in.is_open())
        {
            cout << "Error: Cannot open " << rulesFile << endl;
            return 0;
        }

        int count = 0;
        string line;

        while (count < maxRules && getline(in, line))
        {
            if (line.empty())
            {
                continue;
            }

            istringstream ss(line);

            string idText, ip, portText;
            string protocol, action;

            if (!getline(ss, idText, '|') ||
                !getline(ss, ip, '|') ||
                !getline(ss, portText, '|') ||
                !getline(ss, protocol, '|') ||
                !getline(ss, action))
            {
                cout << "Skipping invalid rule record." << endl;
                continue;
            }

            try
            {
                if (!action.empty() && action.back() == '\r')
                {
                    action.pop_back();
                }

                int id = stoi(idText);
                int port = stoi(portText);

                rules[count] = FirewallRule(
                    id, ip, port, protocol, action
                );

                count++;
            }
            catch (const exception&)
            {
                cout << "Skipping invalid rule data." << endl;
            }
        }

        in.close();

        return count;
    }

    // Save All Rules
    void saveRules(const FirewallRule rules[], int count)
    {
        ofstream out(rulesFile);

        if (!out.is_open())
        {
            cout << "Error: Cannot open " << rulesFile << endl;
            return;
        }

        for (int i = 0; i < count; i++)
        {
            out << rules[i].getId() << "|"
                << rules[i].getIpAddress() << "|"
                << rules[i].getPort() << "|"
                << rules[i].getProtocol() << "|"
                << rules[i].getAction() << endl;
        }

        out.close();
    }

    // Append New Rule
    void appendRule(const FirewallRule& rule)
    {
        ofstream out(rulesFile, ios::app);

        if (!out.is_open())
        {
            cout << "Error: Cannot open " << rulesFile << endl;
            return;
        }

        out << rule.getId() << "|"
            << rule.getIpAddress() << "|"
            << rule.getPort() << "|"
            << rule.getProtocol() << "|"
            << rule.getAction() << endl;

        out.close();
    }

    // Log Activity
    void logActivity(const FirewallRule& rule)
    {
        ofstream out(logFile, ios::app);

        if (!out.is_open())
        {
            cout << "Error: Cannot open " << logFile << endl;
            return;
        }

        if (rule.getAction() == "ALLOW")
        {
            out << rule.getIpAddress() << " - ALLOWED" << endl;
        }
        else
        {
            out << rule.getIpAddress() << " - BLOCKED" << endl;
        }

        out.close();
    }

    // Show Activity Log
    void showLog()
    {
        ifstream in(logFile);

        if (!in.is_open())
        {
            cout << "Error: Cannot open " << logFile << endl;
            return;
        }

        string line;

        while (getline(in, line))
        {
            cout << line << endl;
        }

        in.close();
    }
};
