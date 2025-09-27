#include "./include/server.h"

using namespace std;

Server::Server(
            int port, int trigMode, int timeoutMS, bool OptLinger,
            int sqlport, const char* sqlUser, const char* sqlPwd,  //database relevant
            const char* dbName, int connPoolNum, int threadNum,
            bool openLog, int logLevel, int logQueSize             //log relevant
        ):port_(port), timeoutMS_(timeoutMS), openLinger_(OptLinger),
        isClose_(false)
{

}