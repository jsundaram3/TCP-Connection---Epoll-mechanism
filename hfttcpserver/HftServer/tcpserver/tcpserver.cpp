#include "tcpserver.h"
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/tcp.h>
#include <cstring>
#include <thread>
#include <mutex>
#include <fcntl.h>
#include <ctime>
#include <cstring>
#include <sstream>
#include <errno.h> // For errno

#define BUFFER_SIZE 1024
#define MAX_EVENTS 100

TCPServer::TCPServer() : server_fd(-1), epoll_fd(-1) {}

TCPServer::~TCPServer()
{
    stop();
}

void TCPServer::stop()
{
    // Close Server fd
    if (server_fd != -1)
    {
        close(server_fd);
        server_fd = -1;
    }

    // Main thread waits to join epoll thread
    if (epollWorkerThread.joinable())
        epollWorkerThread.join();

    // Close epoll fd
    if (epoll_fd != -1)
    {
        close(epoll_fd);
        epoll_fd = -1;
    }

   //Server Stopped Gracefully
}

bool TCPServer::initialize(int port, const string& ipaddress)
{
    cout << "Initializing the Server..." << endl;

    struct sockaddr_in address;
    int opt = -1;

    //Create Server socket for Listening client connection request.
    if((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        cout << "Server socket creation failed !" << endl;
        return false;
    }

    //Set socket option to reuse the ipaddress and port
    if(setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
    {
        cout<< "sockopt failed !" <<endl;
        return false;
    }

    //Create event polling
    if((epoll_fd = epoll_create1(0)) == -1)
    {
        cout <<"Epoll creation failed !" << endl;
        return false;
    }

    //Set the server address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; 
    address.sin_port = htons(port);

    //Bind ipadress and the server socket
    if(bind(server_fd, (struct sockaddr*) &address, sizeof(address)) < 0)
    {
        cout << "Socket binding failed!" << endl;
        return false;
    }

    //Start Listening to the Client Connection requests.
    if(listen(server_fd, SOMAXCONN) < 0)
    {
        cout << "Listen failed!" << endl;
    }

    cout << "Server Initialized on ipaddress " << ipaddress << " on port " << port << endl;
    return true;

}

void TCPServer::start()
{
    //Start epoll Worker thread to watch the epoll interest list.
    epollWorkerThread = thread(&TCPServer::epollWatchFunc, this);
    struct sockaddr_in client_address;
    socklen_t addrlen = sizeof(client_address);
    char buffer[BUFFER_SIZE] = {0};
    int client_socket = -1;

    cout << "Waiting for Clients ....." << endl;
    while(1) //Infinite loop to accept connections continuously
    {
        if((client_socket = accept(server_fd, (struct sockaddr*) &client_address, &addrlen)) < 0)
        {
            cout << "Client connection not accpeted !" <<endl;
        }
        cout << "Client Connection Accepted..." << endl;

        //Set the client socket to non blocking
        setSocketNonBlocking(client_socket);

        //Add client socket to epoll interest list.
        struct epoll_event ev;
        ev.events = EPOLLIN | EPOLLOUT |EPOLLERR | EPOLLET;
        ev.data.fd = client_socket;
        epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_socket, &ev);

        cout << "Client addedd to epoll interest list." << endl;
    }
}

void TCPServer::epollWatchFunc()
{
    while(1)
    {
        struct epoll_event events[MAX_EVENTS];

        int event_count = epoll_wait(epoll_fd, events, MAX_EVENTS, -1); //Blocking call
        for(int i=0; i < event_count; i++)
        {

            int client_fd = events[i].data.fd;

            //Receiving data from client to Server
            if(events[i].events & EPOLLIN)
            {
                //Push task to thread pool for sending data
                taskpool.push([this, client_fd](int thread_id)
                            {this->handleRecv(client_fd);});
            }
            //Writing to the server send buffer
            else if(events[i].events & EPOLLOUT)
            {
                //Push to threadpool for sending data
                taskpool.push([this, client_fd](int thread_id)
                            {this->handleSend(client_fd);});
            }
            else if(events[i].events & EPOLLERR)
            {
                //Error handling
                taskpool.push([this, client_fd](int thread_id)
                            {this->handleError(client_fd);});
            }
        }
    }

}

bool TCPServer::setSocketNonBlocking(int socket_id)
{
    int flags = fcntl(socket_id, F_GETFL, 0);

    if(flags == -1)
    {
        cout << "Error getting socket flags !" << endl;
        return false;
    }

    flags |= O_NONBLOCK;
    if(fcntl(socket_id, F_SETFL, flags) == -1)
    {
        cout << "Error setting socket flags as non blocking!" << endl;
        return false;
    }
    cout << "Socket set to non blocking..." <<endl;
    return true;
}

void TCPServer::handleRecv(int client_socket)
{
    char buffer[BUFFER_SIZE];

    //Loop it to get all the binary data
    int bytesRead = recv(client_socket, buffer, BUFFER_SIZE, 0);
    
    if(bytesRead == 0) //Client closed the connection
    {
        cout << "Client Requested disconnection - Disconnected. " << endl;
        close(client_socket);
    }
    //Send it to the business Logic


}

void TCPServer::handleSend(int client_socket)
{
    string hi = "Hi Im sending some text to the client. Later i will be changed to binary stream send";

    int bytesToSend = hi.length();
    int bytesSent = send(client_socket, &hi/*state.sendBuffer.c_str() + state.bytesSent*/, bytesToSend, 0); 

}

void TCPServer::handleError(int client_socket)
{
    

}