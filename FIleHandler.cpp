#pragma once
#include <fstream>
#include <iostream>
#include <string>
#include "FirewallRule.cpp"
using namespace std;

class FileHandler {
    private:
        string rulesFile;
        string logFile;
    
    public:
        FileHandler(const string& ruleFile = "firewall.txt",
                    const string& logFile = "activity_log.txt"){
                        this->rulesFile = ruleFile;
                        this->logFile = logFile;

                        ofstream(ruleFile, ios::app);
                        ofstream(logFile, ios::app);
                    }
        
        int loadRules(FirewallRule rules[], int maxRules){
            ifstream in(rulesFile);
            if(!in.is_open()){
                cout << "Error: cannot open " << rulesFile << endl;
                return 0;
            }

            int count = 0;
            string idText, ip, portText, protocol, action;

            while (count < maxRules && getline(in, idText, '|')) {
                getline(in, ip, '|');
                getline(in, portText, '|');
                getline(in, protocol, '|');
                getline(in, action);            // last part: up to end of line

                rules[count] = FirewallRule(std::stoi(idText), ip, std::stoi(portText),
                                        protocol, action);
                count++;
            }

            in.close();
            return count;
        }

        void saveRules(const FirewallRule rules[], int count){
            ofstream out(rulesFile);
            if (!out.is_open()){
                cout << "Error: cannot open " << rulesFile << endl;
                return;
            }

            for (int i = 0; i < count; i++){
                out << rules[i].getId() << "|"
                    << rules[i].getIpAddress() << "|"
                    << rules[i].getPort() << "|"
                    << rules[i].getProtocol() << "|"
                    << rules[i].getAction() << endl;
            }
            out.close();
        }

        void appendRule(const FirewallRule& rule){
            ofstream out(rulesFile, ios::app);
            if(!out.is_open()){
                cout << "Error: cannot open " << rulesFile << endl;
                return;
            }

            out << rule.getId() << "|"
                << rule.getIpAddress() << "|"
                << rule.getPort() << "|"
                << rule.getProtocol() << "|"
                << rule.getAction() << endl;
            out.close();
        }

        void logActivity(const FirewallRule& rule){
            ofstream out(logFile, ios::app);
            if(!out.is_open()){
                cout << "Error: cannot open " << logFile << endl;
                return;
            }

            if(rule.getAction() == "Allow"){
                out << rule.getIpAddress() << " - ALLOWED" << endl;
            } else {
                out << rule.getIpAddress() << " - BLOCKED" << endl;
            }
            out.close();
        }

        void showLog(){
            ifstream in(logFile);
            if(!in.is_open()){
                cout << "Error: cannot open " << logFile << endl;
                return;
            }

            string line;
            while (getline(in, line)){
                cout << line << endl;
            }
            in.close();
        }
};