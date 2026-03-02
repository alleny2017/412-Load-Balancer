#include "Request.h"
#include <cstdlib>

Request::Request()
{
    requestID = 0;
    ipIn = 0;
    ipOut = 0;
    processingTime = 0;
    jobType = 'P';
}

Request::Request(long long id, long long in, long long out, int time, char type)
{
    requestID = id;
    ipIn = in;
    ipOut = out;
    processingTime = time;
    jobType = type;
}

long long Request::getRequestID() const
{
    return requestID;
}

long long Request::getIPIn() const
{
    return ipIn;
}

long long Request::getIPOut() const
{
    return ipOut;
}

int Request::getProcessingTime() const
{
    return processingTime;
}

char Request::getJobType() const
{
    return jobType;
}

long long Request::generateRandomIP()
{
    return (rand() % 255) + 1;  // Range: 1–255 inclusive
}

int Request::generateRandomProcessingTime()
{
    return (rand() % 100) + 1;  // Range: 1–100 inclusive
}

char Request::generateRandomJobType()
{
    return (rand() % 2 == 0) ? 'P' : 'S';
}