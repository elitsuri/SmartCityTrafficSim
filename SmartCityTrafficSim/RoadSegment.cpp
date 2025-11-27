// File: RoadSegment.cpp
#include "RoadSegment.h"
#include "Node.h"
#include "GlobalConfig.h"
#include <cmath>

RoadSegment::RoadSegment(int id, std::shared_ptr<Node> from, std::shared_ptr<Node> to,
                         RoadType type, int lanes)
    : id(id), fromNode(from), toNode(to), type(type), lanes(lanes),
      currentSpeed(0.0), density(0.0), vehicleCount(0) {
    
    calculateLength();
    calculateCapacity();
    
    // Set speed limit based on road type
    switch (type) {
        case RoadType::Local:
            speedLimit = 40.0;
            break;
        case RoadType::Arterial:
            speedLimit = 60.0;
            break;
        case RoadType::Highway:
            speedLimit = 100.0;
            break;
        case RoadType::BusLane:
            speedLimit = 50.0;
            break;
        case RoadType::TramLine:
            speedLimit = 70.0;
            break;
    }
}

void RoadSegment::calculateLength() {
    QPointF p1 = fromNode->getPosition();
    QPointF p2 = toNode->getPosition();
    
    double dx = p2.x() - p1.x();
    double dy = p2.y() - p1.y();
    length = std::sqrt(dx * dx + dy * dy);
}

void RoadSegment::calculateCapacity() {
    // Capacity based on lanes and length (vehicles per km)
    const double vehiclesPerLaneKm = 100.0;
    capacity = (length / 1000.0) * lanes * vehiclesPerLaneKm;
    
    if (capacity < 5.0) {
        capacity = 5.0; // Minimum capacity
    }
}

bool RoadSegment::isCongested() const {
    auto& config = GlobalConfig::getInstance();
    return density > config.congestionThreshold;
}
