#include <iostream>
#include <ctime>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include "LoadBalancer.h"

static std::unordered_map<std::string, std::string> loadConfig(const std::string& filename) {
    std::unordered_map<std::string, std::string> cfg;
    std::ifstream in(filename);
    if (!in.is_open()) return cfg;

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::stringstream ss(line);
        std::string key, value;
        if (std::getline(ss, key, '=') && std::getline(ss, value)) {
            while (!key.empty() && (key.back() == ' ' || key.back() == '\t')) key.pop_back();
            while (!value.empty() && (value.front() == ' ' || value.front() == '\t')) value.erase(value.begin());
            cfg[key] = value;
        }
    }
    return cfg;
}

static int getInt(const std::unordered_map<std::string, std::string>& cfg,
                  const std::string& key, int defVal) {
    auto it = cfg.find(key);
    if (it == cfg.end()) return defVal;
    try { return std::stoi(it->second); } catch (...) { return defVal; }
}

static double getDouble(const std::unordered_map<std::string, std::string>& cfg,
                        const std::string& key, double defVal) {
    auto it = cfg.find(key);
    if (it == cfg.end()) return defVal;
    try { return std::stod(it->second); } catch (...) { return defVal; }
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    auto cfg = loadConfig("config.txt");

    int serverCount = getInt(cfg, "serverCount", 10);
    int runtime = getInt(cfg, "runtime", 10000);
    int initialQueueMultiplier = getInt(cfg, "initialQueueMultiplier", 100);
    double arrivalProbability = getDouble(cfg, "arrivalProbability", 0.33);

    if (arrivalProbability < 0.0) arrivalProbability = 0.0;
    if (arrivalProbability > 1.0) arrivalProbability = 1.0;

    std::ofstream logFile("log.txt");

    logFile << "Load Balancer Simulation Log\n";
    logFile << "Servers: " << serverCount << "\n";
    logFile << "Runtime: " << runtime << " cycles\n";
    logFile << "Initial Queue Multiplier: " << initialQueueMultiplier << "\n";
    logFile << "Arrival Probability: " << arrivalProbability << "\n\n";

    LoadBalancer lb(serverCount);

    int initialRequests = serverCount * initialQueueMultiplier;
    for (int i = 0; i < initialRequests; i++)
        lb.generateRandomRequest(i);

    for (int t = 0; t < runtime; t++) {
        if ((double)rand() / RAND_MAX < arrivalProbability)
            lb.generateRandomRequest(t + 10000);

        lb.processCycle();

        logFile << "Cycle: " << t
                << " | Queue Size: " << lb.getQueueSize()
                << " | Server Count: " << lb.getServerCount()
                << " | Max Queue Size: " << lb.getMaxQueueSize()
                << " | Scale Up Count: " << lb.getScaleUpCount()
                << " | Scale Down Count: " << lb.getScaleDownCount()
                << "\n";
    }

    lb.printSummary();

    logFile << "\n--- Final Metrics ---\n";
    logFile << "Max Queue Size: " << lb.getMaxQueueSize() << "\n";
    logFile << "Scale Up Count: " << lb.getScaleUpCount() << "\n";
    logFile << "Scale Down Count: " << lb.getScaleDownCount() << "\n";
    logFile << "Final Queue Size: " << lb.getQueueSize() << "\n";
    logFile << "Final Server Count: " << lb.getServerCount() << "\n";

    logFile << "\nSimulation Complete\n";
    logFile.close();

    std::cout << "Log written to log.txt\n";
    return 0;
}