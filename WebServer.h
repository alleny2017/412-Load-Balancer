#ifndef WEBSERVER_H
#define WEBSERVER_H

#include "Request.h"

/**
 * @class WebServer
 * @brief Simulates a single web server responsible for processing requests.
 *
 * The WebServer class represents an individual server in the load balancing
 * simulation. Each server can process one Request at a time. The server
 * tracks how many clock cycles remain before the current request is finished.
 *
 * The LoadBalancer assigns requests to idle servers and advances them
 * through processing using clock cycles.
 */
class WebServer {
private:
    long long serverID;     /**< Unique identifier for the server */
    bool isValid;           /**< Indicates whether the server is active */
    int remainingTime;      /**< Remaining processing time in clock cycles */
    Request currentRequest; /**< The request currently assigned to this server */

public:

    /**
     * @brief Constructs a WebServer with a given ID.
     *
     * Initializes the server with a unique identifier.
     *
     * @param id Unique server ID.
     */
    WebServer(long long id);

    /**
     * @brief Checks if the server is currently idle.
     *
     * A server is considered idle if it is not processing a request.
     *
     * @return True if the server is idle, false otherwise.
     */
    bool isIdle() const;

    /**
     * @brief Assigns a request to this server.
     *
     * Sets the current request and initializes the remaining processing time.
     *
     * @param req The Request object to process.
     */
    void assignRequest(const Request& req);

    /**
     * @brief Processes one clock cycle.
     *
     * Decrements the remaining processing time if a request is active.
     * When the remaining time reaches zero, the request is complete.
     */
    void processOneCycle();

    /**
     * @brief Checks if the current request has finished processing.
     *
     * @return True if processing is complete, false otherwise.
     */
    bool isFinished() const;

    /**
     * @brief Returns the server ID.
     *
     * @return The unique server identifier.
     */
    long long getServerID() const;
};

#endif