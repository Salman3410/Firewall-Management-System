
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

    // Create Backup
    bool backupFile()
    {
        ifstream in(rulesFile.c_str());
        ofstream out((rulesFile + ".bak").c_str());

        if (!in || !out)
            return false;

        char ch;

        while (in.get(ch))
            out.put(ch);

        out.close();

        return !in.bad() && out.good();
    }

    // Restore Backup
    bool restoreBackup()
    {
        ifstream in((rulesFile + ".bak").c_str());
        ofstream out(rulesFile.c_str());

        if (!in || !out)
            return false;

        char ch;

        while (in.get(ch))
            out.put(ch);

        out.close();

        return !in.bad() && out.good();
    }

public:

    // Constructor
    FileHandler(const string& ruleFile = "firewall.txt",
                const string& logFile = "activity_log.txt")
    {
        rulesFile = ruleFile;
        this->logFile = logFile;

        ofstream ruleOut(rulesFile.c_str(), ios::app);
        ofstream logOut(logFile.c_str(), ios::app);
    }

    // Load Rules
    int loadRules(FirewallRule rules[], int maxRules)
    {
        if (maxRules <= 0)
            return 0;

        ifstream in(rulesFile.c_str());

        if (!in.is_open())
        {
            cout << "Cannot open firewall file!\n";
            return -1;
        }

        int count = 0;
        string line;

        while (count < maxRules && getline(in, line))
        {
            if (line.empty())
                continue;

            istringstream ss(line);

            string idText, ip, portText;
            string protocol, action;

            if (!getline(ss, idText, '|') ||
                !getline(ss, ip, '|') ||
                !getline(ss, portText, '|') ||
                !getline(ss, protocol, '|') ||
                !getline(ss, action) ||
                action.find('|') != string::npos)
            {
                cout << "Corrupted record skipped!\n";
                continue;
            }

            if (!action.empty() &&
                action[action.length() - 1] == '\r')
                action.erase(action.length() - 1);

            int id, port;
            char extra;

            stringstream idStream(idText);
            stringstream portStream(portText);

            if (!(idStream >> id) || (idStream >> extra) ||
                !(portStream >> port) || (portStream >> extra))
            {
                cout << "Invalid record skipped!\n";
                continue;
            }

            FirewallRule rule(id, ip, port, protocol, action);

            string reason;

            if (!rule.isValid(reason))
            {
                cout << "Invalid rule skipped: "
                     << reason << endl;
                continue;
            }

            rules[count] = rule;
            count++;
        }

        if (in.bad())
        {
            cout << "Error reading file!\n";
            return -1;
        }

        in.close();

        return count;
    }

    // Save All Rules
    void saveRules(const FirewallRule rules[], int count)
    {
        if (count < 0 || count > 100)
        {
            cout << "Invalid rule count!\n";
            return;
        }

        // Validate Rules
        for (int i = 0; i < count; i++)
        {
            string reason;

            if (!rules[i].isValid(reason))
            {
                cout << "Invalid rule: " << reason << endl;
                return;
            }
        }

        // Create Backup
        if (!backupFile())
        {
            cout << "Backup failed! Saving cancelled.\n";
            return;
        }

        // Save Rules
        ofstream out(rulesFile.c_str(), ios::trunc);

        if (!out.is_open())
        {
            cout << "Cannot open firewall file!\n";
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

        // Restore Backup if Saving Fails
        if (out.fail())
        {
            cout << "Saving failed! Restoring backup.\n";

            if (!restoreBackup())
                cout << "Backup restoration failed!\n";

            return;
        }

        cout << "Rules saved successfully!\n";
    }

    // Append New Rule
    void appendRule(const FirewallRule& rule)
    {
        string reason;

        if (!rule.isValid(reason))
        {
            cout << "Invalid rule!\n";
            return;
        }

        FirewallRule rules[100];

        int count = loadRules(rules, 100);

        if (count < 0 || count >= 100)
            return;

        for (int i = 0; i < count; i++)
        {
            if (rules[i].getId() == rule.getId())
            {
                cout << "Duplicate Rule ID!\n";
                return;
            }
        }

        rules[count] = rule;

        saveRules(rules, count + 1);
    }

    // Log Activity
    void logActivity(const FirewallRule& rule)
    {
        ofstream out(logFile.c_str(), ios::app);

        if (!out.is_open())
        {
            cout << "Cannot open activity log!\n";
            return;
        }

        if (rule.getAction() == "ALLOW")
            out << rule.getIpAddress() << " - ALLOWED\n";

        else if (rule.getAction() == "BLOCK")
            out << rule.getIpAddress() << " - BLOCKED\n";

        out.close();
    }

    // Show Activity Log
    void showLog()
    {
        ifstream in(logFile.c_str());

        if (!in.is_open())
        {
            cout << "Cannot open activity log!\n";
            return;
        }

        string line;

        while (getline(in, line))
            cout << line << endl;

        in.close();
    }
};
