#include <iostream>
#include <windows.h>
#include "TerminalColors.h"
#include "FirewallManager.cpp"
using namespace std;

void setupConsole()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

void printBanner()
{
    cout << FMSColor::CYAN << R"(
    ███████╗  ███╗   ███╗  ███████╗
    ██╔════╝  ████╗ ████║  ██╔════╝
    █████╗    ██╔████╔██║  ███████╗
    ██╔══╝    ██║╚██╔╝██║  ╚════██║
    ██║       ██║ ╚═╝ ██║  ███████║
    ╚═╝       ╚═╝     ╚═╝  ╚══════╝
)" << FMSColor::RESET;

    cout << FMSColor::WHITE
         << "       FIREWALL MANAGEMENT SYSTEM\n"
         << FMSColor::RESET;
    cout << "\n";
}

int main()
{
    setupConsole();  
    printBanner();

    FirewallManager firewall;
    firewall.menu();

    return 0;
}