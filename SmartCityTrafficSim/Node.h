// File: Node.h
#pragma once

#include <QString>
#include <QPointF>
#include <memory>
#include <vector>

enum class NodeType {
    Intersection,
    Roundabout,
    BusStop,
    TramStop
};

class Node {
public:
    Node(int id, const QPointF& position, NodeType type = NodeType::Intersection);
    
    int getId() const { return id; }
    QPointF getPosition() const { return position; }
    NodeType getType() const { return type; }
    QString getName() const { return name; }
    
    void setName(const QString& name) { this->name = name; }
    
    bool hasTrafficLight() const { return hasLight; }
    void setTrafficLight(bool enabled) { hasLight = enabled; }
    
    double getDensity() const { return density; }
    void setDensity(double d) { density = d; }
    
private:
    int id;
    QPointF position;
    NodeType type;
    QString name;
    bool hasLight;
    double density; // Current traffic density at this node
};
