// File: MapFactory.h
#pragma once

#include <vector>
#include <memory>
#include <QString>

class Node;
class RoadSegment;

enum class ScenarioType {
    CityCenter,
    IndustrialArea,
    Suburbs,
    Mixed
};

struct MapData {
    std::vector<std::shared_ptr<Node>> nodes;
    std::vector<std::shared_ptr<RoadSegment>> roads;
    QString description;
};

class MapFactory {
public:
    static MapData createMap(ScenarioType scenario);
    
private:
    static MapData createCityCenter();
    static MapData createIndustrialArea();
    static MapData createSuburbs();
    static MapData createMixed();
    
    static void createGridNetwork(MapData& map, int gridWidth, int gridHeight, 
                                  double cellSize, double offsetX, double offsetY);
};
