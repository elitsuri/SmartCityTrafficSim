// File: PublicTransportRoute.cpp
#include "PublicTransportRoute.h"
#include "Node.h"
#include "GlobalConfig.h"

PublicTransportRoute::PublicTransportRoute(int id, const QString& name, TransportType type)
    : id(id), name(name), type(type), frequency(10) {
    
    auto& config = GlobalConfig::getInstance();
    
    if (type == TransportType::Bus) {
        capacity = config.busCapacity;
    } else {
        capacity = config.tramCapacity;
    }
}

void PublicTransportRoute::addStop(std::shared_ptr<Node> stop) {
    stops.push_back(stop);
}
