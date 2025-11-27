// File: TrafficEngine.cpp
#include "TrafficEngine.h"
#include "Node.h"
#include "RoadSegment.h"
#include "Vehicle.h"
#include "TrafficLight.h"
#include "PublicTransportRoute.h"
#include "VehicleFactory.h"
#include "GlobalConfig.h"
#include "Logger.h"
#include <algorithm>
#include <random>

TrafficEngine::TrafficEngine(QObject* parent)
    : QObject(parent), simulationTime(0.0), simulationSpeed(1.0),
      lastUpdateTime(0), threadRunning(false) {
    
    currentState = std::make_unique<IdleState>();
    currentState->enter(this);
    
    auto& config = GlobalConfig::getInstance();
    updateTimer.setInterval(config.tickIntervalMs);
    
    connect(&updateTimer, &QTimer::timeout, this, &TrafficEngine::onTimerTick);
    
    Logger::getInstance().info("TrafficEngine initialized");
}

TrafficEngine::~TrafficEngine() {
    stop();
    if (updateThread && updateThread->joinable()) {
        threadRunning = false;
        updateThread->join();
    }
}

void TrafficEngine::initialize(ScenarioType scenario) {
    std::lock_guard<std::mutex> lock(dataMutex);
    
    setupScenario(scenario);
    
    Logger::getInstance().info(QString("Initialized scenario with %1 nodes and %2 roads")
        .arg(nodes.size()).arg(roads.size()));
}

void TrafficEngine::setupScenario(ScenarioType scenario) {
    // Clear existing data
    vehicles.clear();
    trafficLights.clear();
    publicRoutes.clear();
    nodes.clear();
    roads.clear();
    
    // Create map
    MapData mapData = MapFactory::createMap(scenario);
    nodes = mapData.nodes;
    roads = mapData.roads;
    
    // Setup path finding
    pathFindingService.setGraph(nodes, roads);
    
    // Create traffic lights
    createTrafficLights();
    
    // Create initial vehicles
    int initialVehicleCount = 0;
    switch (scenario) {
        case ScenarioType::CityCenter: initialVehicleCount = 150; break;
        case ScenarioType::IndustrialArea: initialVehicleCount = 80; break;
        case ScenarioType::Suburbs: initialVehicleCount = 100; break;
        case ScenarioType::Mixed: initialVehicleCount = 120; break;
    }
    
    vehicles = VehicleFactory::createVehiclesForScenario(scenario, nodes, initialVehicleCount);
    
    // Assign paths to vehicles
    assignPathsToVehicles();
    
    simulationTime = 0.0;
    statisticsService.reset();
}

void TrafficEngine::createTrafficLights() {
    int lightId = 0;
    
    for (const auto& node : nodes) {
        if (node->hasTrafficLight()) {
            auto light = std::make_shared<TrafficLight>(lightId++, node);
            trafficLights.push_back(light);
        }
    }
    
    Logger::getInstance().info(QString("Created %1 traffic lights").arg(trafficLights.size()));
}

void TrafficEngine::assignPathsToVehicles() {
    for (auto& vehicle : vehicles) {
        auto start = vehicle->getCurrentNode();
        auto dest = vehicle->getDestination();
        
        if (start && dest) {
            auto path = pathFindingService.findPath(start, dest);
            if (path.has_value()) {
                vehicle->setPath(path.value());
            }
        }
    }
}

void TrafficEngine::start() {
    changeState(std::make_unique<RunningState>());
    elapsedTimer.start();
    lastUpdateTime = elapsedTimer.elapsed();
    updateTimer.start();
    
    Logger::getInstance().info("Simulation started");
}

void TrafficEngine::pause() {
    changeState(std::make_unique<PausedState>());
    updateTimer.stop();
    
    Logger::getInstance().info("Simulation paused");
}

void TrafficEngine::resume() {
    changeState(std::make_unique<RunningState>());
    lastUpdateTime = elapsedTimer.elapsed();
    updateTimer.start();
    
    Logger::getInstance().info("Simulation resumed");
}

void TrafficEngine::stop() {
    changeState(std::make_unique<IdleState>());
    updateTimer.stop();
    simulationTime = 0.0;
    
    Logger::getInstance().info("Simulation stopped");
}

void TrafficEngine::reset() {
    stop();
    
    std::lock_guard<std::mutex> lock(dataMutex);
    vehicles.clear();
    trafficLights.clear();
    simulationTime = 0.0;
    statisticsService.reset();
    
    Logger::getInstance().info("Simulation reset");
}

void TrafficEngine::changeState(std::unique_ptr<SimulationState> newState) {
    if (currentState) {
        currentState->exit(this);
    }
    
    currentState = std::move(newState);
    currentState->enter(this);
    
    emit simulationStateChanged(currentState->getName());
}

void TrafficEngine::onTimerTick() {
    qint64 currentTime = elapsedTimer.elapsed();
    double deltaTime = (currentTime - lastUpdateTime) / 1000.0; // Convert to seconds
    deltaTime *= simulationSpeed;
    lastUpdateTime = currentTime;
    
    if (dynamic_cast<RunningState*>(currentState.get())) {
        updateSimulation(deltaTime);
    }
}

void TrafficEngine::updateSimulation(double deltaTime) {
    std::lock_guard<std::mutex> lock(dataMutex);
    
    simulationTime += deltaTime;
    
    currentState->update(this, deltaTime);
    
    updateVehicles(deltaTime);
    updateTrafficLights(deltaTime);
    updateRoadStatistics();
    updateStatistics();
    
    emit trafficUpdated();
}

void TrafficEngine::updateVehicles(double deltaTime) {
    for (auto& vehicle : vehicles) {
        vehicle->update(deltaTime);
    }
    
    // Remove vehicles that reached destination
    vehicles.erase(
        std::remove_if(vehicles.begin(), vehicles.end(),
            [](const std::shared_ptr<Vehicle>& v) {
                return v->hasReachedDestination();
            }),
        vehicles.end()
    );
}

void TrafficEngine::updateTrafficLights(double deltaTime) {
    for (auto& light : trafficLights) {
        light->update(deltaTime);
    }
}

void TrafficEngine::updateRoadStatistics() {
    // Reset road statistics
    for (auto& road : roads) {
        road->setVehicleCount(0);
        road->setCurrentSpeed(road->getSpeedLimit());
    }
    
    // Count vehicles on each road
    for (const auto& vehicle : vehicles) {
        // Find which road segment the vehicle is on
        // This is simplified - in reality we'd need more sophisticated tracking
        for (auto& road : roads) {
            // Check if vehicle is near this road
            // Simplified logic
        }
    }
    
    // Calculate density and current speed
    for (auto& road : roads) {
        double density = road->getVehicleCount() / road->getCapacity();
        road->setDensity(density);
        
        // Reduce speed based on density
        double currentSpeed = road->getSpeedLimit() * (1.0 - density * 0.7);
        road->setCurrentSpeed(currentSpeed);
    }
}

void TrafficEngine::updateStatistics() {
    statisticsService.update(vehicles, roads);
    emit statisticsUpdated(statisticsService.getCurrentStats());
}

void TrafficEngine::addVehicle(int count) {
    if (nodes.size() < 2) return;
    
    std::lock_guard<std::mutex> lock(dataMutex);
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> nodeDist(0, static_cast<int>(nodes.size()) - 1);
    
    for (int i = 0; i < count; ++i) {
        int startIdx = nodeDist(gen);
        int destIdx = nodeDist(gen);
        
        while (destIdx == startIdx) {
            destIdx = nodeDist(gen);
        }
        
        auto vehicle = VehicleFactory::createVehicle(
            static_cast<int>(vehicles.size()) + 1000,
            VehicleType::Car,
            nodes[startIdx],
            nodes[destIdx]
        );
        
        auto path = pathFindingService.findPath(nodes[startIdx], nodes[destIdx]);
        if (path.has_value()) {
            vehicle->setPath(path.value());
            vehicles.push_back(vehicle);
        }
    }
}

void TrafficEngine::removeVehicle(int id) {
    std::lock_guard<std::mutex> lock(dataMutex);
    
    vehicles.erase(
        std::remove_if(vehicles.begin(), vehicles.end(),
            [id](const std::shared_ptr<Vehicle>& v) {
                return v->getId() == id;
            }),
        vehicles.end()
    );
}

void TrafficEngine::setSimulationSpeed(double speed) {
    simulationSpeed = speed;
    Logger::getInstance().info(QString("Simulation speed set to %1x").arg(speed));
}

void TrafficEngine::setPathStrategy(PathStrategy strategy) {
    std::lock_guard<std::mutex> lock(dataMutex);
    pathFindingService.setStrategy(strategy);
    
    // Recalculate paths for all vehicles
    assignPathsToVehicles();
}

const std::vector<std::shared_ptr<Node>>& TrafficEngine::getNodes() const {
    return nodes;
}

const std::vector<std::shared_ptr<RoadSegment>>& TrafficEngine::getRoads() const {
    return roads;
}

const std::vector<std::shared_ptr<Vehicle>>& TrafficEngine::getVehicles() const {
    return vehicles;
}

const std::vector<std::shared_ptr<TrafficLight>>& TrafficEngine::getTrafficLights() const {
    return trafficLights;
}

TrafficStats TrafficEngine::getCurrentStats() const {
    return statisticsService.getCurrentStats();
}

const std::deque<TrafficStats>& TrafficEngine::getStatsHistory() const {
    return statisticsService.getHistory();
}

QString TrafficEngine::getCurrentStateName() const {
    return currentState ? currentState->getName() : "Unknown";
}
