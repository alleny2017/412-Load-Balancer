#include "Firewall.h"

void Firewall::blockIP(long long ip)
{
    blockedIPs.push_back(ip);
}

bool Firewall::isBlocked(long long ip) const
{
    for (long long blocked : blockedIPs)
    {
        if (blocked == ip)
        {
            return true;
        }
    }
    return false;
}