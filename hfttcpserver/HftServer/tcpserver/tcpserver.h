#ifndef __TCPSERVER_H__
#define __TCPSERVER_H__

#include <string>
#include <sys/epoll.h>
#include "ctpl_stl.h"
#include <unordered_map>

using namespace std;

class TCPServer
{
    public:
        TCPServer();
        virtual ~TCPServer();

        bool initialize(int port, const string& ipaddress="0.0.0.0"); //Initail Setup
        void start(); //start the server - Accept Connections
        void stop(); //Graceful stop of the server

    private:
        //Variables
        int server_fd;
        int epoll_fd;
        thread epollWorkerThread; //Dedicated thread for epoll wait()        
        static ctpl::thread_pool taskpool;

        //Functions
        void epollWatchFunc();
        void handleRecv(int client_socket);
        void handleSend(int client_socket);
        void handleError(int client_socket);
        bool setSocketNonBlocking(int socket_id);


};

#endif //__TCPSERVER_H__