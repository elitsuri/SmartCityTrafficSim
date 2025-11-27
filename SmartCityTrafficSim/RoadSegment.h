// File: RoadSegment.h
#pragma once

#include <memory>
#include <vector>

class Node;

enum class RoadType {
    Local,
    Arterial,
    Highway,
    BusLane,
    TramLine
};

class RoadSegment {
public:
    RoadSegment(int id, std::shared_ptr<Node> from, std::shared_ptr<Node> to, 
                RoadType type = RoadType::Arterial, int lanes = 2);
    
    int getId() const { return id; }
    std::shared_ptr<Node> getFrom() const { return fromNode; }
    std::shared_ptr<Node> getTo() const { return toNode; }
    RoadType getType() const { return type; }
    int getLanes() const { return lanes; }
    
    double getLength() const { return length; }
    double getSpeedLimit() const { return speedLimit; }
    void setSpeedLimit(double speed) { speedLimit = speed; }
    
    double getCurrentSpeed() const { return currentSpeed; }
    void setCurrentSpeed(double speed) { currentSpeed = speed; }
    
    double getDensity() const { return density; }
    void setDensity(double d) { density = d; }
    
    int getVehicleCount() const { return vehicleCount; }
    void setVehicleCount(int count) { vehicleCount = count; }
    
    double getCapacity() const { return capacity; }
    
    bool isCongested() const;
    
private:
    int id;
    std::shared_ptr<Node> fromNode;
    std::shared_ptr<Node> toNode;
    RoadType type;
    int lanes;
    double length;
    double speedLimit;
    double currentSpeed;
    double density;
    int vehicleCount;
    double capacity;
    
    void calculateLength();
    void calculateCapacity();
};
