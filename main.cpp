#include <iostream>
#include "AllowRule.cpp"
#include "BlockRule.cpp"
using namespace std;

int main() {
    AllowRule allow(1, "192.168.1.10", 80, "TCP");
    BlockRule block(2, "10.0.0.5", 22, "TCP");

    cout << "--- Rules after creation ---" << endl;
    allow.display();
    block.display();

    cout << "\n--- Using getters ---" << endl;
    cout << "Allow rule ID:     " << allow.getId() << endl;
    cout << "Allow rule action: " << allow.getAction() << endl;
    cout << "Block rule IP:     " << block.getIpAddress() << endl;
    cout << "Block rule port:   " << block.getPort() << endl;

    block.setIpAddress("10.0.0.99");
    block.setId(3);
    block.setPort(23);
    block.setProtocol("UDP");

    cout << "\n--- After using setters on the block rule ---" << endl;
    block.display();

    return 0;
}
