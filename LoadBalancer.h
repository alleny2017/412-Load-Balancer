#ifndef LOADBALANCER_H
#define LOADBALANCER_H

#include <queue>
#include <vector>
#include "WebServer.h"
#include "Firewall.h"

/**
 * @class LoadBalancer
 * @brief Manages incoming requests and distributes them across WebServer instances.
 *
 * The LoadBalancer class simulates a real-world load balancer by maintaining a queue
 * of Request objects and assigning them to available WebServer objects for processing.
 * It also supports dynamic scaling of the number of servers based on queue load,
 * using upper/lower thresholds and a cooldown to prevent constant scaling.
 *
 * In addition, the load balancer tracks statistics such as:
 *  - total processed requests
 *  - maximum (peak) queue size
 *  - how many times the system scaled up/down
 */
class LoadBalancer {
private:
    std::queue<Request> requestQueue;   /**< Queue of pending requests waiting to be processed */
    std::vector<WebServer*> servers;    /**< Dynamic list of active server pointers */
    Firewall firewall;                  /**< Firewall used to accept/reject incoming requests */

    long long clock;                    /**< Current simulation clock cycle */
    long long totalProcessed;           /**< Total number of requests processed by servers */
    long long serverCounter;            /**< Counter used to assign unique server IDs */

    int lowerThreshold;                 /**< Queue-size lower threshold per server for scaling down */
    int upperThreshold;                 /**< Queue-size upper threshold per server for scaling up */

    int lastScaleTime;                  /**< Clock cycle when the last scaling event occurred */
    int scaleCooldown;                  /**< Minimum cycles required between scaling events */

    int maxQueueSize = 0;               /**< Maximum (peak) queue size observed during the simulation */
    int scaleUpCount = 0;               /**< Number of times the load balancer scaled up */
    int scaleDownCount = 0;             /**< Number of times the load balancer scaled down */

public:
    /**
     * @brief Constructs a LoadBalancer with an initial number of servers.
     *
     * Initializes the simulation clock and creates the specified number of WebServer
     * instances.
     *
     * @param initialServers Number of servers to start with.
     */
    LoadBalancer(int initialServers);

    /**
     * @brief Adds a request to the queue.
     *
     * If a firewall is used to filter traffic, the request may be accepted or rejected
     * depending on firewall rules (implementation-dependent).
     *
     * @param req The request to enqueue.
     */
    void addRequest(const Request& req);

    /**
     * @brief Generates a random request and enqueues it.
     *
     * Uses Request helper functions to generate random IP addresses, processing time,
     * and job type.
     *
     * @param id The request ID to assign to the generated request.
     */
    void generateRandomRequest(long long id);

    /**
     * @brief Advances the simulation by one clock cycle.
     *
     * Typically performs tasks such as:
     *  - Assigning queued requests to idle servers
     *  - Processing one cycle on each server
     *  - Updating statistics (e.g., totalProcessed, maxQueueSize)
     *  - Triggering dynamic scaling decisions
     */
    void processCycle();

    /**
     * @brief Dynamically scales the number of servers based on current load.
     *
     * Uses queue size and server count with upper/lower thresholds to decide whether
     * to add or remove a server. A cooldown is applied to prevent rapid scaling.
     */
    void scaleServers();

    /**
     * @brief Adds one new WebServer to the active server list.
     *
     * Allocates a new WebServer dynamically, assigns it a unique ID, and stores
     * the pointer in the servers vector.
     */
    void addServer();

    /**
     * @brief Removes one WebServer from the active server list.
     *
     * Deletes the last server pointer in the servers vector and removes it,
     * as long as at least one server remains (implementation-dependent).
     */
    void removeServer();

    /**
     * @brief Returns the current queue size.
     * @return Number of requests waiting in the queue.
     */
    int getQueueSize() const;

    /**
     * @brief Returns the current number of active servers.
     * @return Number of servers currently in the servers vector.
     */
    int getServerCount() const;

    /**
     * @brief Prints a summary of the simulation results.
     *
     * Typically includes total cycles, total processed requests, remaining queue size,
     * and final server count, plus any additional tracked metrics.
     */
    void printSummary() const;

    /**
     * @brief Gets the maximum (peak) queue size observed.
     * @return Peak queue size.
     */
    int getMaxQueueSize() const;

    /**
     * @brief Gets the number of times the load balancer scaled up.
     * @return Scale-up count.
     */
    int getScaleUpCount() const;

    /**
     * @brief Gets the number of times the load balancer scaled down.
     * @return Scale-down count.
     */
    int getScaleDownCount() const;
};

#endif