// File: PathFindingService.h
#pragma once

#include <vector>
#include <memory>
#include <unordered_map>
#include <optional>

class Node;
class RoadSegment;

enum class PathStrategy {
    Shortest,
    Fastest,
    EcoFriendly
};

class PathFindingService {
public:
    PathFindingService();
    
    void setGraph(const std::vector<std::shared_ptr<Node>>& nodes,
                  const std::vector<std::shared_ptr<RoadSegment>>& roads);
    
    std::optional<std::vector<std::shared_ptr<Node>>> findPath(
        std::shared_ptr<Node> start,
        std::shared_ptr<Node> goal,
        PathStrategy strategy = PathStrategy::Shortest);
    
    void setStrategy(PathStrategy strategy) { currentStrategy = strategy; }
    PathStrategy getStrategy() const { return currentStrategy; }
    
private:
    std::vector<std::shared_ptr<Node>> nodes;
    std::vector<std::shared_ptr<RoadSegment>> roads;
    std::unordered_map<int, std::vector<std::pair<std::shared_ptr<Node>, std::shared_ptr<RoadSegment>>>> adjacencyList;
    PathStrategy currentStrategy;
    
    void buildAdjacencyList();
    
    std::optional<std::vector<std::shared_ptr<Node>>> dijkstraSearch(
        std::shared_ptr<Node> start,
        std::shared_ptr<Node> goal);
    
    std::optional<std::vector<std::shared_ptr<Node>>> aStarSearch(
        std::shared_ptr<Node> start,
        std::shared_ptr<Node> goal);
    
    double heuristic(std::shared_ptr<Node> a, std::shared_ptr<Node> b) const;
    double getCost(std::shared_ptr<Node> from, std::shared_ptr<Node> to, std::shared_ptr<RoadSegment> road) const;
};
