#include <iostream>
#include "FirewallManager.cpp"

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

       FIREWALL MANAGEMENT SYSTEM
)" << endl;

}

int main()
{
    printBanner();

    FirewallManager firewall;
    firewall.menu();

    return 0;
}