#include <iostream>
#include "AllowRule.cpp"
#include "BlockRule.cpp"
using namespace std;

int main() {
    // 1. Create objects using the child classes
    AllowRule allow(1, "192.168.1.10", 80, "TCP");
    BlockRule block(2, "10.0.0.5", 22, "TCP");

    // 2. display() is written once in FirewallRule,
    //    but both children can use it (this is inheritance)
    cout << "--- Rules after creation ---" << std::endl;
    allow.display();
    block.display();

    // 3. Getters
    cout << "\n--- Using getters ---" << std::endl;
    cout << "Allow rule ID:     " << allow.getId() << std::endl;
    cout << "Allow rule action: " << allow.getAction() << std::endl;
    cout << "Block rule IP:     " << block.getIpAddress() << std::endl;
    cout << "Block rule port:   " << block.getPort() << std::endl;

    // 4. Setters
    block.setIpAddress("10.0.0.99");
    block.setId(3);
    block.setPort(23);
    block.setProtocol("UDP");

    cout << "\n--- After using setters on the block rule ---" << std::endl;
    block.display();

    return 0;
}
