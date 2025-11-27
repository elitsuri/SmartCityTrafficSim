// File: PathFindingService.cpp
#include "PathFindingService.h"
#include "Node.h"
#include "RoadSegment.h"
#include <queue>
#include <unordered_set>
#include <cmath>
#include <algorithm>

PathFindingService::PathFindingService()
    : currentStrategy(PathStrategy::Fastest) {
}

void PathFindingService::setGraph(const std::vector<std::shared_ptr<Node>>& nodes,
                                   const std::vector<std::shared_ptr<RoadSegment>>& roads) {
    this->nodes = nodes;
    this->roads = roads;
    buildAdjacencyList();
}

void PathFindingService::buildAdjacencyList() {
    adjacencyList.clear();
    
    for (const auto& road : roads) {
        auto from = road->getFrom();
        auto to = road->getTo();
        
        adjacencyList[from->getId()].emplace_back(to, road);
    }
}

double PathFindingService::heuristic(std::shared_ptr<Node> a, std::shared_ptr<Node> b) const {
    QPointF pa = a->getPosition();
    QPointF pb = b->getPosition();
    
    double dx = pb.x() - pa.x();
    double dy = pb.y() - pa.y();
    
    return std::sqrt(dx * dx + dy * dy);
}

double PathFindingService::getCost(std::shared_ptr<Node> from, std::shared_ptr<Node> to,
                                    std::shared_ptr<RoadSegment> road) const {
    double cost = road->getLength();
    
    switch (currentStrategy) {
        case PathStrategy::Shortest:
            // Just use distance
            break;
            
        case PathStrategy::Fastest:
            // Consider current traffic conditions
            if (road->getCurrentSpeed() > 0.0) {
                cost = cost / road->getCurrentSpeed();
            } else {
                cost = cost / road->getSpeedLimit();
            }
            
            // Penalty for congestion
            cost *= (1.0 + road->getDensity());
            break;
            
        case PathStrategy::EcoFriendly:
            // Prefer routes with fewer stops
            cost *= (1.0 + road->getDensity() * 0.5);
            break;
    }
    
    return cost;
}

std::optional<std::vector<std::shared_ptr<Node>>> PathFindingService::findPath(
    std::shared_ptr<Node> start,
    std::shared_ptr<Node> goal,
    PathStrategy strategy) {
    
    currentStrategy = strategy;
    
    // Use A* for better performance
    return aStarSearch(start, goal);
}

std::optional<std::vector<std::shared_ptr<Node>>> PathFindingService::aStarSearch(
    std::shared_ptr<Node> start,
    std::shared_ptr<Node> goal) {
    
    using NodeCost = std::pair<double, std::shared_ptr<Node>>;
    
    std::priority_queue<NodeCost, std::vector<NodeCost>, std::greater<NodeCost>> openSet;
    std::unordered_map<int, double> gScore;
    std::unordered_map<int, std::shared_ptr<Node>> cameFrom;
    std::unordered_set<int> closedSet;
    
    gScore[start->getId()] = 0.0;
    double fScore = heuristic(start, goal);
    openSet.emplace(fScore, start);
    
    while (!openSet.empty()) {
        auto current = openSet.top().second;
        openSet.pop();
        
        if (current->getId() == goal->getId()) {
            // Reconstruct path
            std::vector<std::shared_ptr<Node>> path;
            auto node = current;
            
            while (node) {
                path.push_back(node);
                auto it = cameFrom.find(node->getId());
                if (it != cameFrom.end()) {
                    node = it->second;
                } else {
                    break;
                }
            }
            
            std::reverse(path.begin(), path.end());
            return path;
        }
        
        closedSet.insert(current->getId());
        
        auto it = adjacencyList.find(current->getId());
        if (it == adjacencyList.end()) {
            continue;
        }
        
        for (const auto& [neighbor, road] : it->second) {
            if (closedSet.count(neighbor->getId())) {
                continue;
            }
            
            double tentativeGScore = gScore[current->getId()] + getCost(current, neighbor, road);
            
            if (gScore.find(neighbor->getId()) == gScore.end() || 
                tentativeGScore < gScore[neighbor->getId()]) {
                
                cameFrom[neighbor->getId()] = current;
                gScore[neighbor->getId()] = tentativeGScore;
                double fScore = tentativeGScore + heuristic(neighbor, goal);
                openSet.emplace(fScore, neighbor);
            }
        }
    }
    
    return std::nullopt; // No path found
}

std::optional<std::vector<std::shared_ptr<Node>>> PathFindingService::dijkstraSearch(
    std::shared_ptr<Node> start,
    std::shared_ptr<Node> goal) {
    
    // Similar to A* but without heuristic
    return aStarSearch(start, goal);
}
