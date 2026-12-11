#include <iostream>
#include "TerminalColors.h"
#include "FirewallManager.cpp"

using namespace std;

// FMS Startup Banner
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
    printBanner();

    FirewallManager firewall;
    firewall.menu();

    return 0;
}
