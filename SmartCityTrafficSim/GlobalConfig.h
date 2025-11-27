// File: GlobalConfig.h
#pragma once

#include <QColor>
#include <QString>
#include <memory>
#include <mutex>

class GlobalConfig {
public:
    static GlobalConfig& getInstance();
    
    // Simulation parameters
    int tickIntervalMs = 50;
    double simulationSpeed = 1.0;
    
    // Vehicle parameters
    double defaultVehicleSpeed = 50.0; // km/h
    double maxVehicleSpeed = 120.0;
    double minVehicleSpeed = 0.0;
    double vehicleAcceleration = 2.0;
    double vehicleDeceleration = 4.0;
    
    // Traffic parameters
    double congestionThreshold = 0.7;
    double heavyTrafficThreshold = 0.5;
    int trafficLightCycleDuration = 60000; // ms
    int trafficLightGreenDuration = 30000;
    int trafficLightYellowDuration = 3000;
    
    // Graphics parameters
    QColor roadColor = QColor(60, 60, 60);
    QColor intersectionColor = QColor(80, 80, 80);
    QColor vehicleColor = QColor(100, 150, 255);
    QColor busColor = QColor(255, 200, 0);
    QColor emergencyColor = QColor(255, 50, 50);
    QColor backgroundColor = QColor(30, 30, 30);
    
    // Heatmap colors
    QColor heatmapGreen = QColor(0, 255, 0, 100);
    QColor heatmapYellow = QColor(255, 255, 0, 100);
    QColor heatmapRed = QColor(255, 0, 0, 100);
    
    // Map parameters
    double mapWidth = 2000.0;
    double mapHeight = 2000.0;
    int gridSize = 100;
    
    // Statistics
    int historySize = 100;
    
    // Public transport
    int busCapacity = 40;
    int tramCapacity = 150;
    double busStopWaitTime = 30.0; // seconds
    
    GlobalConfig(const GlobalConfig&) = delete;
    GlobalConfig& operator=(const GlobalConfig&) = delete;
    
private:
    GlobalConfig() = default;
    ~GlobalConfig() = default;
};
