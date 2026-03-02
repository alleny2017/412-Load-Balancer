#include "WebServer.h"

WebServer::WebServer(long long id)
{
    serverID = id;
    isValid = true;
    remainingTime = 0;
}

bool WebServer::isIdle() const
{
    return remainingTime == 0;
}

void WebServer::assignRequest(const Request& req)
{
    currentRequest = req;
    remainingTime = req.getProcessingTime();
}

void WebServer::processOneCycle()
{
    if (remainingTime > 0)
    {
        remainingTime--;
    }
}

bool WebServer::isFinished() const
{
    return remainingTime == 0;
}

long long WebServer::getServerID() const
{
    return serverID;
}