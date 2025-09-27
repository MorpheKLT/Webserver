#ifndef SERVER_H
#define SERVER_H

#include <memory>

#include "heaptimer.h"
using namespace std;

class Server{
private:
    int port_;
    int timeoutMS_;
    bool openLinger_;
    bool isClose_;

    unique_ptr<HeapTimer> timer_;

public:
    Server( 
            int port, int trigMode, int timeoutMS, bool OptLinger,
            int sqlport, const char* sqlUser, const char* sqlPwd,  //database relevant
            const char* dbName, int connPoolNum, int threadNum,
            bool openLog, int logLevel, int logQueSize);           //log relevant
    ~Server();
    void start();
};

#endif