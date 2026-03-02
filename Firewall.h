#ifndef FIREWALL_H
#define FIREWALL_H

#include <vector>

/**
 * @class Firewall
 * @brief Blocks specific IP ranges.
 */
class Firewall {
private:
    std::vector<long long> blockedIPs;

public:
    void blockIP(long long ip);
    bool isBlocked(long long ip) const;
};

#endif