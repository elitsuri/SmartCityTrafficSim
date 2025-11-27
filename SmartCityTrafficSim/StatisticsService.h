// File: StatisticsService.h
#pragma once

#include <deque>
#include <memory>
#include <vector>

class Vehicle;
class RoadSegment;

struct TrafficStats {
    double averageSpeed = 0.0;
    double averageTravelTime = 0.0;
    double congestionLevel = 0.0;
    int totalVehicles = 0;
    int stoppedVehicles = 0;
    double pollutionEstimate = 0.0;
};

class StatisticsService {
public:
    StatisticsService();
    
    void update(const std::vector<std::shared_ptr<Vehicle>>& vehicles,
                const std::vector<std::shared_ptr<RoadSegment>>& roads);
    
    TrafficStats getCurrentStats() const { return currentStats; }
    
    const std::deque<TrafficStats>& getHistory() const { return history; }
    
    void reset();
    
    double getCongestionPercentage() const;
    int getCongestedRoadCount() const { return congestedRoadCount; }
    
private:
    TrafficStats currentStats;
    std::deque<TrafficStats> history;
    int maxHistorySize;
    int congestedRoadCount;
    
    void addToHistory(const TrafficStats& stats);
};
