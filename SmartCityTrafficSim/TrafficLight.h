// File: TrafficLight.h
#pragma once

#include <memory>
#include <QString>

class Node;

enum class LightState {
    Red,
    Yellow,
    Green
};

class TrafficLight {
public:
    TrafficLight(int id, std::shared_ptr<Node> node);
    
    int getId() const { return id; }
    std::shared_ptr<Node> getNode() const { return node; }
    
    LightState getState() const { return state; }
    void setState(LightState newState) { state = newState; }
    
    void update(double deltaTime);
    
    int getGreenDuration() const { return greenDuration; }
    int getYellowDuration() const { return yellowDuration; }
    int getRedDuration() const { return redDuration; }
    
    void setGreenDuration(int ms) { greenDuration = ms; }
    void setYellowDuration(int ms) { yellowDuration = ms; }
    void setRedDuration(int ms) { redDuration = ms; }
    
    double getCurrentPhaseProgress() const { return currentPhaseTime; }
    
private:
    int id;
    std::shared_ptr<Node> node;
    LightState state;
    
    int greenDuration;
    int yellowDuration;
    int redDuration;
    
    double currentPhaseTime;
    
    void transitionToNextState();
};
