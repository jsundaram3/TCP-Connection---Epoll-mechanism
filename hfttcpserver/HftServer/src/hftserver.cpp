#include "../tcpserver/tcpserver.h"
#include <iostream>

int main()
{

    TCPServer *pServer = new TCPServer();
    if(pServer != nullptr)
    {
        pServer->initialize(8080); //local host by default
        cout << "Server initialized..."<<endl;
        pServer->start();

        pServer->stop();
        delete pServer;
    }
    else
    {
        cout << "Failed to create server" << endl;
    }

    return 0;
}