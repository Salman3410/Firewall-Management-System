#include <iostream>
#include "FirewallManager.cpp"
#include "TerminalColors.h"

using namespace std;

// FMS Startup Banner
void printBanner()
{
    cout << R"(
    ███████╗  ███╗   ███╗  ███████╗
    ██╔════╝  ████╗ ████║  ██╔════╝
    █████╗    ██╔████╔██║  ███████╗
    ██╔══╝    ██║╚██╔╝██║  ╚════██║
    ██║       ██║ ╚═╝ ██║  ███████║
    ╚═╝       ╚═╝     ╚═╝  ╚══════╝
)" << FMSColor::RESET;

cout << FMSColor::WHITE
     << "FIREWALL MANAGEMENT SYSTEM\n"
     << FMSColor::RESET;

cout << FMSColor::GREEN
     << "MANAGE RULES. CONTROL ACCESS.\n"
     << FMSColor::RESET;

}

int main()
{
    printBanner();

    FirewallManager firewall;
    firewall.menu();

    return 0;
}