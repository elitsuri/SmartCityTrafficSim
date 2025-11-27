// File: MapFactory.cpp
#include "MapFactory.h"
#include "Node.h"
#include "RoadSegment.h"
#include <QPointF>

MapData MapFactory::createMap(ScenarioType scenario) {
    switch (scenario) {
        case ScenarioType::CityCenter:
            return createCityCenter();
        case ScenarioType::IndustrialArea:
            return createIndustrialArea();
        case ScenarioType::Suburbs:
            return createSuburbs();
        case ScenarioType::Mixed:
            return createMixed();
    }
    return MapData();
}

MapData MapFactory::createCityCenter() {
    MapData map;
    map.description = "Dense city center with heavy traffic";
    
    createGridNetwork(map, 8, 8, 150.0, 200.0, 200.0);
    
    return map;
}

MapData MapFactory::createIndustrialArea() {
    MapData map;
    map.description = "Industrial area with wide roads";
    
    createGridNetwork(map, 6, 6, 250.0, 300.0, 300.0);
    
    // Make roads wider (more lanes)
    for (auto& road : map.roads) {
        // This would set more lanes for industrial roads
    }
    
    return map;
}

MapData MapFactory::createSuburbs() {
    MapData map;
    map.description = "Suburban area with residential zones";
    
    createGridNetwork(map, 10, 10, 120.0, 100.0, 100.0);
    
    return map;
}

MapData MapFactory::createMixed() {
    MapData map;
    map.description = "Mixed urban environment";
    
    createGridNetwork(map, 12, 12, 150.0, 100.0, 100.0);
    
    return map;
}

void MapFactory::createGridNetwork(MapData& map, int gridWidth, int gridHeight,
                                   double cellSize, double offsetX, double offsetY) {
    int nodeId = 0;
    int roadId = 0;
    
    // Create nodes in a grid pattern
    for (int y = 0; y < gridHeight; ++y) {
        for (int x = 0; x < gridWidth; ++x) {
            double posX = offsetX + x * cellSize;
            double posY = offsetY + y * cellSize;
            
            auto node = std::make_shared<Node>(nodeId++, QPointF(posX, posY));
            
            // Add traffic lights at intersections (not edges)
            if (x > 0 && x < gridWidth - 1 && y > 0 && y < gridHeight - 1) {
                node->setTrafficLight(true);
            }
            
            map.nodes.push_back(node);
        }
    }
    
    // Create horizontal roads
    for (int y = 0; y < gridHeight; ++y) {
        for (int x = 0; x < gridWidth - 1; ++x) {
            int fromIdx = y * gridWidth + x;
            int toIdx = y * gridWidth + (x + 1);
            
            auto road1 = std::make_shared<RoadSegment>(roadId++, 
                map.nodes[fromIdx], map.nodes[toIdx], RoadType::Arterial, 2);
            
            auto road2 = std::make_shared<RoadSegment>(roadId++,
                map.nodes[toIdx], map.nodes[fromIdx], RoadType::Arterial, 2);
            
            map.roads.push_back(road1);
            map.roads.push_back(road2);
        }
    }
    
    // Create vertical roads
    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight - 1; ++y) {
            int fromIdx = y * gridWidth + x;
            int toIdx = (y + 1) * gridWidth + x;
            
            auto road1 = std::make_shared<RoadSegment>(roadId++,
                map.nodes[fromIdx], map.nodes[toIdx], RoadType::Arterial, 2);
            
            auto road2 = std::make_shared<RoadSegment>(roadId++,
                map.nodes[toIdx], map.nodes[fromIdx], RoadType::Arterial, 2);
            
            map.roads.push_back(road1);
            map.roads.push_back(road2);
        }
    }
}
