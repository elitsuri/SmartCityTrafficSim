// File: StatisticsService.cpp
#include "StatisticsService.h"
#include "Vehicle.h"
#include "RoadSegment.h"
#include "GlobalConfig.h"
#include <algorithm>
#include <numeric>

StatisticsService::StatisticsService()
    : maxHistorySize(GlobalConfig::getInstance().historySize), congestedRoadCount(0) {
}

void StatisticsService::update(const std::vector<std::shared_ptr<Vehicle>>& vehicles,
                                const std::vector<std::shared_ptr<RoadSegment>>& roads) {
    
    currentStats = TrafficStats();
    currentStats.totalVehicles = static_cast<int>(vehicles.size());
    
    if (vehicles.empty()) {
        addToHistory(currentStats);
        return;
    }
    
    // Calculate average speed
    double totalSpeed = std::accumulate(vehicles.begin(), vehicles.end(), 0.0,
        [](double sum, const std::shared_ptr<Vehicle>& v) {
            return sum + v->getSpeed();
        });
    currentStats.averageSpeed = totalSpeed / vehicles.size();
    
    // Calculate average travel time
    double totalTravelTime = std::accumulate(vehicles.begin(), vehicles.end(), 0.0,
        [](double sum, const std::shared_ptr<Vehicle>& v) {
            return sum + v->getTravelTime();
        });
    currentStats.averageTravelTime = totalTravelTime / vehicles.size();
    
    // Count stopped vehicles
    currentStats.stoppedVehicles = std::count_if(vehicles.begin(), vehicles.end(),
        [](const std::shared_ptr<Vehicle>& v) {
            return v->getSpeed() < 1.0;
        });
    
    // Calculate congestion level from roads
    congestedRoadCount = 0;
    if (!roads.empty()) {
        double totalDensity = std::accumulate(roads.begin(), roads.end(), 0.0,
            [this](double sum, const std::shared_ptr<RoadSegment>& r) {
                if (r->isCongested()) {
                    congestedRoadCount++;
                }
                return sum + r->getDensity();
            });
        currentStats.congestionLevel = totalDensity / roads.size();
    }
    
    // Estimate pollution (simplified: based on stopped vehicles and congestion)
    currentStats.pollutionEstimate = 
        (currentStats.stoppedVehicles * 2.0 + currentStats.congestionLevel * 100.0);
    
    addToHistory(currentStats);
}

void StatisticsService::addToHistory(const TrafficStats& stats) {
    history.push_back(stats);
    
    if (static_cast<int>(history.size()) > maxHistorySize) {
        history.pop_front();
    }
}

void StatisticsService::reset() {
    currentStats = TrafficStats();
    history.clear();
    congestedRoadCount = 0;
}

double StatisticsService::getCongestionPercentage() const {
    return currentStats.congestionLevel * 100.0;
}
