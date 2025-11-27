// File: TrafficLight.cpp
#include "TrafficLight.h"
#include "Node.h"
#include "GlobalConfig.h"

TrafficLight::TrafficLight(int id, std::shared_ptr<Node> node)
    : id(id), node(node), state(LightState::Red), currentPhaseTime(0.0) {
    
    auto& config = GlobalConfig::getInstance();
    greenDuration = config.trafficLightGreenDuration;
    yellowDuration = config.trafficLightYellowDuration;
    redDuration = config.trafficLightGreenDuration;
}

void TrafficLight::update(double deltaTime) {
    currentPhaseTime += deltaTime * 1000.0; // Convert to ms
    
    int currentPhaseDuration = 0;
    
    switch (state) {
        case LightState::Green:
            currentPhaseDuration = greenDuration;
            break;
        case LightState::Yellow:
            currentPhaseDuration = yellowDuration;
            break;
        case LightState::Red:
            currentPhaseDuration = redDuration;
            break;
    }
    
    if (currentPhaseTime >= currentPhaseDuration) {
        transitionToNextState();
        currentPhaseTime = 0.0;
    }
}

void TrafficLight::transitionToNextState() {
    switch (state) {
        case LightState::Green:
            state = LightState::Yellow;
            break;
        case LightState::Yellow:
            state = LightState::Red;
            break;
        case LightState::Red:
            state = LightState::Green;
            break;
    }
}
