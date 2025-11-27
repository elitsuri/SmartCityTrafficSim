// File: TrafficEngine.h
#pragma once

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>
#include <vector>
#include <memory>
#include <mutex>
#include <thread>
#include "SimulationState.h"
#include "PathFindingService.h"
#include "StatisticsService.h"
#include "MapFactory.h"

class Node;
class RoadSegment;
class Vehicle;
class TrafficLight;
class PublicTransportRoute;

class TrafficEngine : public QObject {
    Q_OBJECT
    
public:
    explicit TrafficEngine(QObject* parent = nullptr);
    ~TrafficEngine();
    
    void initialize(ScenarioType scenario);
    void start();
    void pause();
    void resume();
    void stop();
    void reset();
    
    void setSimulationSpeed(double speed);
    double getSimulationSpeed() const { return simulationSpeed; }
    
    const std::vector<std::shared_ptr<Node>>& getNodes() const;
    const std::vector<std::shared_ptr<RoadSegment>>& getRoads() const;
    const std::vector<std::shared_ptr<Vehicle>>& getVehicles() const;
    const std::vector<std::shared_ptr<TrafficLight>>& getTrafficLights() const;
    
    TrafficStats getCurrentStats() const;
    const std::deque<TrafficStats>& getStatsHistory() const;
    
    QString getCurrentStateName() const;
    double getSimulationTime() const { return simulationTime; }
    
    void addVehicle(int count = 1);
    void removeVehicle(int id);
    
    void setPathStrategy(PathStrategy strategy);
    
signals:
    void trafficUpdated();
    void statisticsUpdated(const TrafficStats& stats);
    void incidentOccurred(const QString& description);
    void simulationStateChanged(const QString& newState);
    
private slots:
    void onTimerTick();
    
private:
    // State management
    std::unique_ptr<SimulationState> currentState;
    void changeState(std::unique_ptr<SimulationState> newState);
    
    // Core data
    std::vector<std::shared_ptr<Node>> nodes;
    std::vector<std::shared_ptr<RoadSegment>> roads;
    std::vector<std::shared_ptr<Vehicle>> vehicles;
    std::vector<std::shared_ptr<TrafficLight>> trafficLights;
    std::vector<std::shared_ptr<PublicTransportRoute>> publicRoutes;
    
    // Services
    PathFindingService pathFindingService;
    StatisticsService statisticsService;
    
    // Timing
    QTimer updateTimer;
    QElapsedTimer elapsedTimer;
    double simulationTime;
    double simulationSpeed;
    qint64 lastUpdateTime;
    
    // Threading
    std::mutex dataMutex;
    std::unique_ptr<std::thread> updateThread;
    bool threadRunning;
    
    // Update methods
    void updateSimulation(double deltaTime);
    void updateVehicles(double deltaTime);
    void updateTrafficLights(double deltaTime);
    void updateRoadStatistics();
    void updateStatistics();
    
    // Path finding
    void assignPathsToVehicles();
    
    // Scenario setup
    void setupScenario(ScenarioType scenario);
    void createTrafficLights();
    
    friend class IdleState;
    friend class RunningState;
    friend class PausedState;
    friend class EditingState;
};
