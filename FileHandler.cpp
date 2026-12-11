#pragma once
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "FirewallRule.cpp"
#include "TerminalColors.h"
using namespace std;

class FileHandler
{
private:

    string rulesFile;
    string logFile;

    // Copy file (used for backup and restore)
    bool copyFile(const string& source, const string& destination)
    {
        ifstream in(source.c_str(), ios::binary);

        if (!in.is_open())
            return false;

        ofstream out(destination.c_str(),
                     ios::binary | ios::trunc);

        if (!out.is_open())
            return false;

        char ch;

        while (in.get(ch))
            out.put(ch);

        out.close();

        return !in.bad() && out.good();
    }

    // Backup and restore
    bool backupFile()
    {
        return copyFile(rulesFile, rulesFile + ".bak");
    }

    bool restoreBackup()
    {
        return copyFile(rulesFile + ".bak", rulesFile);
    }

    // Validate integer from file
    bool parseInteger(const string& text, int& value)
    {
        stringstream ss(text);
        char extra;

        return (ss >> value) && !(ss >> extra);
    }

    // Append activity to log
    bool appendLog(const string& entry)
    {
        ofstream out(logFile.c_str(), ios::app);

        if (!out.is_open())
        {
            cout << "Cannot open activity log.\n";
            return false;
        }

        out << entry << '\n';
        out.close();

        if (!out)
        {
            cout << "Failed to write activity log.\n";
            return false;
        }

        return true;
    }

public:

    // Constructor
    FileHandler(
        const string& ruleFile = "firewall.txt",
        const string& activityFile = "activity_log.txt"
    )
        : rulesFile(ruleFile), logFile(activityFile)
    {
        ofstream rulesOut(rulesFile.c_str(), ios::app);
        ofstream logOut(logFile.c_str(), ios::app);
    }

    // Load rules
    int loadRules(FirewallRule rules[], int maxRules)
    {
        if (maxRules <= 0)
            return 0;

        ifstream in(rulesFile.c_str());

        if (!in.is_open())
        {
            cout << "Cannot open firewall file.\n";
            return -1;
        }

        int count = 0;
        string line;

        while (count < maxRules && getline(in, line))
        {
            if (line.empty())
                continue;

            istringstream ss(line);

            string idText, ip, portText, protocol, action;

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

            if (!action.empty() && action.back() == '\r')
                action.pop_back();

            int id, port;

            if (!parseInteger(idText, id) ||
                !parseInteger(portText, port))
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

            rules[count++] = rule;
        }

        if (in.bad())
        {
            cout << "Error reading firewall file!\n";
            return -1;
        }

        return count;
    }

    // Save rules
    bool saveRules(const FirewallRule rules[], int count)
    {
        if (count < 0 || count > 100)
        {
            cout << "Invalid rule count!\n";
            return false;
        }

        // Validate rules
        for (int i = 0; i < count; i++)
        {
            string reason;

            if (!rules[i].isValid(reason))
            {
                cout << "Invalid rule: " << reason << endl;
                return false;
            }
        }

        // Create backup
        if (!backupFile())
        {
            cout << "Backup failed! Saving cancelled.\n";
            return false;
        }

        // Save rules
        ofstream out(rulesFile.c_str(), ios::trunc);

        if (!out.is_open())
        {
            cout << "Cannot open firewall file!\n";
            return false;
        }

        for (int i = 0; i < count; i++)
        {
            out << rules[i].getId() << "|"
                << rules[i].getIpAddress() << "|"
                << rules[i].getPort() << "|"
                << rules[i].getProtocol() << "|"
                << rules[i].getAction() << '\n';
        }

        out.close();

        // Restore backup if saving fails
        if (!out)
        {
            cout << "Saving failed! Restoring backup...\n";

            if (!restoreBackup())
                cout << "Backup restoration failed!\n";

            return false;
        }

        return true;
    }

    // Log rule activities
    bool logRuleActivity(
        const FirewallRule& rule,
        const string& event
    )
    {
        ostringstream entry;

        entry << "RULE " << event
              << " | ID: " << rule.getId()
              << " | IP: " << rule.getIpAddress()
              << " | PORT: " << rule.getPort()
              << " | PROTOCOL: " << rule.getProtocol()
              << " | ACTION: " << rule.getAction();

        return appendLog(entry.str());
    }

    // Log traffic decisions
    bool logTraffic(
        const string& ip,
        int port,
        const string& protocol,
        const string& decision,
        const string& reason
    )
    {
        ostringstream entry;
    
        entry << "TRAFFIC CHECK"
              << " | IP: " << ip
              << " | PORT: " << port
              << " | PROTOCOL: " << protocol
              << " | DECISION: " << decision
              << " | REASON: " << reason;
    
        return appendLog(entry.str());
    }

   // Display activity history
    void showLog()
    {
        ifstream in(logFile.c_str());
    
        if (!in.is_open())
        {
            FMSColor::printError("Cannot open activity log.");
            return;
        }
    
        string line;
        bool empty = true;
    
        while (getline(in, line))
        {
            // ERROR - RED
            if (line.find("ERROR") != string::npos ||
                line.find("FAILED") != string::npos)
            {
                FMSColor::printError(line);
            }
        
            // WARNING - YELLOW
            else if (line.find("WARNING") != string::npos ||
                     line.find("WARN") != string::npos)
            {
                FMSColor::printWarning(line);
            }
        
            // TRAFFIC CHECK - WHITE
            else if (line.find("TRAFFIC CHECK") != string::npos)
            {
                cout << FMSColor::WHITE
                     << line
                     << FMSColor::RESET << '\n';
            }
        
            // BLOCKED - RED
            else if (line.find("BLOCKED") != string::npos ||
                     line.find("ACTION: BLOCK") != string::npos)
            {
                cout << FMSColor::RED
                     << line
                     << FMSColor::RESET << '\n';
            }
        
            // ALLOWED - GREEN
            else if (line.find("ALLOWED") != string::npos ||
                     line.find("ACTION: ALLOW") != string::npos)
            {
                cout << FMSColor::GREEN
                     << line
                     << FMSColor::RESET << '\n';
            }
        
            // OTHER ACTIVITY - CYAN
            else
            {
                cout << FMSColor::CYAN
                     << line
                     << FMSColor::RESET << '\n';
            }
        
            empty = false;
        }
    
        if (empty)
        {
            FMSColor::printWarning("Activity log is empty.");
        }
    }
};