#include "LoadBalancer.h"
#include <iostream>

LoadBalancer::LoadBalancer(int initialServers)
{
    // Simulation counters
    clock = 0;
    totalProcessed = 0;
    serverCounter = 0;

    // Scaling thresholds
    lowerThreshold = 50;
    upperThreshold = 80;

    // Cooldown tracking
    lastScaleTime = 0;
    scaleCooldown = 100;

    // Create initial servers
    for (int i = 0; i < initialServers; ++i)
    {
        addServer();
    }
}

void LoadBalancer::addRequest(const Request& req)
{
    if (!firewall.isBlocked(req.getIPIn()))
    {
        requestQueue.push(req);
    }
}

void LoadBalancer::generateRandomRequest(long long id)
{
    Request req(
        id,
        Request::generateRandomIP(),
        Request::generateRandomIP(),
        Request::generateRandomProcessingTime(),
        Request::generateRandomJobType()
    );

    addRequest(req);
}

void LoadBalancer::processCycle()
{
    // Increment simulation clock
    clock++;

    // Process each server
    for (WebServer* server : servers)
    {
        server->processOneCycle();

        if (server->isIdle() && !requestQueue.empty())
        {
            Request req = requestQueue.front();
            requestQueue.pop();

            server->assignRequest(req);
            totalProcessed++;
        }
    }

    // Track max queue size
    int currentQueueSize = static_cast<int>(requestQueue.size());
    if (currentQueueSize > maxQueueSize)
    {
        maxQueueSize = currentQueueSize;
    }

    // Apply scaling logic
    scaleServers();
}

void LoadBalancer::scaleServers()
{
    if (clock - lastScaleTime < scaleCooldown)
    {
        return;
    }

    int queueSize = static_cast<int>(requestQueue.size());
    int serverCount = static_cast<int>(servers.size());

    if (queueSize > upperThreshold * serverCount)
    {
        addServer();
        scaleUpCount++;
        lastScaleTime = clock;
    }
    else if (queueSize < lowerThreshold * serverCount && serverCount > 1)
    {
        removeServer();
        scaleDownCount++;        // Track scale down
        lastScaleTime = clock;
    }
}

void LoadBalancer::addServer()
{
    WebServer* newServer = new WebServer(++serverCounter);
    servers.push_back(newServer);
}

void LoadBalancer::removeServer()
{
    if (!servers.empty())
    {
        WebServer* lastServer = servers.back();
        delete lastServer;
        servers.pop_back();
    }
}

int LoadBalancer::getQueueSize() const
{
    return static_cast<int>(requestQueue.size());
}

int LoadBalancer::getServerCount() const
{
    return static_cast<int>(servers.size());
}

int LoadBalancer::getMaxQueueSize() const 
{ 
    return maxQueueSize; 
}

int LoadBalancer::getScaleUpCount() const 
{  
    return scaleUpCount; 
}
int LoadBalancer::getScaleDownCount() const { 
    return scaleDownCount; 
}

void LoadBalancer::printSummary() const
{
    std::cout << "Total Clock Cycles: " << clock << std::endl;
    std::cout << "Total Processed Requests: " << totalProcessed << std::endl;
    std::cout << "Remaining Queue Size: " << requestQueue.size() << std::endl;
    std::cout << "Final Server Count: " << servers.size() << std::endl;
}