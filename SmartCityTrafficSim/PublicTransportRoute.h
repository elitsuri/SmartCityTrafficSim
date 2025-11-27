// File: PublicTransportRoute.h
#pragma once

#include <QString>
#include <vector>
#include <memory>

class Node;

enum class TransportType {
    Bus,
    Tram
};

class PublicTransportRoute {
public:
    PublicTransportRoute(int id, const QString& name, TransportType type);
    
    int getId() const { return id; }
    QString getName() const { return name; }
    TransportType getType() const { return type; }
    
    void addStop(std::shared_ptr<Node> stop);
    const std::vector<std::shared_ptr<Node>>& getStops() const { return stops; }
    
    void setFrequency(int minutes) { frequency = minutes; }
    int getFrequency() const { return frequency; }
    
    void setCapacity(int cap) { capacity = cap; }
    int getCapacity() const { return capacity; }
    
private:
    int id;
    QString name;
    TransportType type;
    std::vector<std::shared_ptr<Node>> stops;
    int frequency; // Minutes between vehicles
    int capacity;
};
