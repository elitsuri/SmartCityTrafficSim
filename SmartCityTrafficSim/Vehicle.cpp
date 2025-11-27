// File: Vehicle.cpp
#include "Vehicle.h"
#include "Node.h"
#include "GlobalConfig.h"
#include <cmath>

Vehicle::Vehicle(int id, VehicleType type, std::shared_ptr<Node> start, std::shared_ptr<Node> destination)
    : id(id), type(type), state(VehicleState::Moving),
      position(start->getPosition()), speed(0.0),
      currentNode(start), destination(destination),
      pathIndex(0), distanceTraveled(0.0), travelTime(0.0) {
    
    auto& config = GlobalConfig::getInstance();
    
    switch (type) {
        case VehicleType::Car:
            maxSpeed = config.defaultVehicleSpeed;
            acceleration = config.vehicleAcceleration;
            break;
        case VehicleType::Bus:
            maxSpeed = config.defaultVehicleSpeed * 0.8;
            acceleration = config.vehicleAcceleration * 0.7;
            break;
        case VehicleType::Tram:
            maxSpeed = config.defaultVehicleSpeed * 0.9;
            acceleration = config.vehicleAcceleration * 0.8;
            break;
        case VehicleType::Emergency:
            maxSpeed = config.maxVehicleSpeed;
            acceleration = config.vehicleAcceleration * 1.5;
            break;
    }
}

void Vehicle::setPath(const std::vector<std::shared_ptr<Node>>& newPath) {
    path = newPath;
    pathIndex = 0;
    if (!path.empty()) {
        currentNode = path[0];
        position = currentNode->getPosition();
    }
}

void Vehicle::update(double deltaTime) {
    if (state == VehicleState::AtDestination || path.empty()) {
        return;
    }
    
    travelTime += deltaTime;
    
    if (state == VehicleState::WaitingAtLight) {
        // Logic for waiting at traffic light would go here
        // For now, just wait a bit and then move
        speed = 0.0;
        return;
    }
    
    moveTowardsNextNode(deltaTime);
}

void Vehicle::moveTowardsNextNode(double deltaTime) {
    if (pathIndex >= path.size() - 1) {
        state = VehicleState::AtDestination;
        speed = 0.0;
        return;
    }
    
    auto nextNode = path[pathIndex + 1];
    QPointF targetPos = nextNode->getPosition();
    
    double dx = targetPos.x() - position.x();
    double dy = targetPos.y() - position.y();
    double distance = std::sqrt(dx * dx + dy * dy);
    
    if (distance < 1.0) {
        // Reached next node
        position = targetPos;
        pathIndex++;
        currentNode = nextNode;
        
        if (pathIndex >= path.size() - 1) {
            state = VehicleState::AtDestination;
            speed = 0.0;
        }
        return;
    }
    
    // Accelerate towards max speed
    if (speed < maxSpeed) {
        speed += acceleration * deltaTime;
        if (speed > maxSpeed) {
            speed = maxSpeed;
        }
    }
    
    // Move towards target
    double travelDistance = speed * deltaTime * (1000.0 / 3600.0); // Convert km/h to m/s
    
    if (travelDistance > distance) {
        travelDistance = distance;
    }
    
    double moveX = (dx / distance) * travelDistance;
    double moveY = (dy / distance) * travelDistance;
    
    position.setX(position.x() + moveX);
    position.setY(position.y() + moveY);
    
    distanceTraveled += travelDistance;
    state = VehicleState::Moving;
}

bool Vehicle::hasReachedDestination() const {
    return state == VehicleState::AtDestination;
}
