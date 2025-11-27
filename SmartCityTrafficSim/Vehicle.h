// File: Vehicle.h
#pragma once

#include <QPointF>
#include <QString>
#include <memory>
#include <vector>
#include <deque>

class Node;
class RoadSegment;

enum class VehicleType {
    Car,
    Bus,
    Tram,
    Emergency
};

enum class VehicleState {
    Moving,
    Stopped,
    WaitingAtLight,
    AtDestination
};

class Vehicle {
public:
    Vehicle(int id, VehicleType type, std::shared_ptr<Node> start, std::shared_ptr<Node> destination);
    
    int getId() const { return id; }
    VehicleType getType() const { return type; }
    VehicleState getState() const { return state; }
    
    QPointF getPosition() const { return position; }
    void setPosition(const QPointF& pos) { position = pos; }
    
    double getSpeed() const { return speed; }
    void setSpeed(double s) { speed = s; }
    
    std::shared_ptr<Node> getDestination() const { return destination; }
    std::shared_ptr<Node> getCurrentNode() const { return currentNode; }
    
    void setPath(const std::vector<std::shared_ptr<Node>>& path);
    const std::vector<std::shared_ptr<Node>>& getPath() const { return path; }
    
    void update(double deltaTime);
    
    bool hasReachedDestination() const;
    
    double getDistanceTraveled() const { return distanceTraveled; }
    double getTravelTime() const { return travelTime; }
    
    void setState(VehicleState newState) { state = newState; }
    
    bool isEmergency() const { return type == VehicleType::Emergency; }
    
private:
    int id;
    VehicleType type;
    VehicleState state;
    QPointF position;
    double speed;
    double maxSpeed;
    double acceleration;
    
    std::shared_ptr<Node> currentNode;
    std::shared_ptr<Node> destination;
    std::vector<std::shared_ptr<Node>> path;
    size_t pathIndex;
    
    double distanceTraveled;
    double travelTime;
    
    void moveTowardsNextNode(double deltaTime);
};
