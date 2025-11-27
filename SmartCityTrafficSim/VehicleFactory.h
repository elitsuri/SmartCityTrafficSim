// File: VehicleFactory.h
#pragma once

#include "Vehicle.h"
#include "MapFactory.h"
#include <memory>
#include <vector>

class Node;

class VehicleFactory {
public:
    static std::shared_ptr<Vehicle> createVehicle(
        int id,
        VehicleType type,
        std::shared_ptr<Node> start,
        std::shared_ptr<Node> destination);
    
    static std::vector<std::shared_ptr<Vehicle>> createVehiclesForScenario(
        ScenarioType scenario,
        const std::vector<std::shared_ptr<Node>>& nodes,
        int count);
    
private:
    static int nextVehicleId;
};
