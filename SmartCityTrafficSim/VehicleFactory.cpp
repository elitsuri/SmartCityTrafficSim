// File: VehicleFactory.cpp
#include "VehicleFactory.h"
#include "Node.h"
#include "MapFactory.h"
#include <random>

int VehicleFactory::nextVehicleId = 1;

std::shared_ptr<Vehicle> VehicleFactory::createVehicle(
    int id,
    VehicleType type,
    std::shared_ptr<Node> start,
    std::shared_ptr<Node> destination) {
    
    return std::make_shared<Vehicle>(id, type, start, destination);
}

std::vector<std::shared_ptr<Vehicle>> VehicleFactory::createVehiclesForScenario(
    ScenarioType scenario,
    const std::vector<std::shared_ptr<Node>>& nodes,
    int count) {
    
    std::vector<std::shared_ptr<Vehicle>> vehicles;
    
    if (nodes.empty()) {
        return vehicles;
    }
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> nodeDist(0, static_cast<int>(nodes.size()) - 1);
    std::uniform_int_distribution<> typeDist(0, 100);
    
    for (int i = 0; i < count; ++i) {
        int startIdx = nodeDist(gen);
        int destIdx = nodeDist(gen);
        
        // Ensure different start and destination
        while (destIdx == startIdx && nodes.size() > 1) {
            destIdx = nodeDist(gen);
        }
        
        // Determine vehicle type based on scenario
        VehicleType type = VehicleType::Car;
        int typeRoll = typeDist(gen);
        
        switch (scenario) {
            case ScenarioType::CityCenter:
                if (typeRoll < 15) type = VehicleType::Bus;
                else if (typeRoll < 20) type = VehicleType::Tram;
                else if (typeRoll < 22) type = VehicleType::Emergency;
                break;
                
            case ScenarioType::IndustrialArea:
                if (typeRoll < 5) type = VehicleType::Bus;
                else if (typeRoll < 7) type = VehicleType::Emergency;
                break;
                
            case ScenarioType::Suburbs:
                if (typeRoll < 10) type = VehicleType::Bus;
                else if (typeRoll < 12) type = VehicleType::Emergency;
                break;
                
            case ScenarioType::Mixed:
                if (typeRoll < 12) type = VehicleType::Bus;
                else if (typeRoll < 15) type = VehicleType::Tram;
                else if (typeRoll < 17) type = VehicleType::Emergency;
                break;
        }
        
        auto vehicle = createVehicle(nextVehicleId++, type, 
                                     nodes[startIdx], nodes[destIdx]);
        vehicles.push_back(vehicle);
    }
    
    return vehicles;
}
