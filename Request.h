#ifndef REQUEST_H
#define REQUEST_H

#include <string>

/**
 * @class Request
 * @brief Represents a single web request handled by the LoadBalancer.
 *
 * The Request class models an incoming web request in the load balancing
 * simulation. Each request contains:
 *  - A unique request ID
 *  - An incoming IP address
 *  - An outgoing IP address
 *  - A processing time (measured in clock cycles)
 *  - A job type ('P' for Processing, 'S' for Streaming)
 *
 * Requests are generated randomly by the LoadBalancer and assigned
 * to available WebServer instances for processing.
 */
class Request {
private:
    long long requestID;     /**< Unique identifier for the request */
    long long ipIn;          /**< Source IP address */
    long long ipOut;         /**< Destination IP address */
    int processingTime;      /**< Time required to process the request (in clock cycles) */
    char jobType;            /**< Type of job: 'P' = Processing, 'S' = Streaming */

public:

    /**
     * @brief Default constructor.
     *
     * Initializes all numeric values to 0 and jobType to 'P'.
     */
    Request();

    /**
     * @brief Parameterized constructor.
     *
     * @param id Unique request ID
     * @param in Source IP address
     * @param out Destination IP address
     * @param time Processing time in clock cycles
     * @param type Job type ('P' or 'S')
     */
    Request(long long id, long long in, long long out, int time, char type);

    /**
     * @brief Gets the request ID.
     * @return The unique request ID.
     */
    long long getRequestID() const;

    /**
     * @brief Gets the source IP address.
     * @return Incoming IP address.
     */
    long long getIPIn() const;

    /**
     * @brief Gets the destination IP address.
     * @return Outgoing IP address.
     */
    long long getIPOut() const;

    /**
     * @brief Gets the processing time.
     * @return Processing time in clock cycles.
     */
    int getProcessingTime() const;

    /**
     * @brief Gets the job type.
     * @return 'P' for Processing or 'S' for Streaming.
     */
    char getJobType() const;

    /**
     * @brief Generates a random IP address.
     * @return Randomly generated IP value.
     */
    static long long generateRandomIP();

    /**
     * @brief Generates a random processing time.
     * @return Random processing time within defined bounds.
     */
    static int generateRandomProcessingTime();

    /**
     * @brief Generates a random job type.
     * @return 'P' or 'S'
     */
    static char generateRandomJobType();
};

#endif