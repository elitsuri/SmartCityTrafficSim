// File: SimulationState.cpp
#include "SimulationState.h"
#include "TrafficEngine.h"
#include "Logger.h"

// IdleState
void IdleState::enter(TrafficEngine* engine) {
    Logger::getInstance().info("Entered Idle state");
}

void IdleState::update(TrafficEngine* engine, double deltaTime) {
    // Do nothing in idle state
}

void IdleState::exit(TrafficEngine* engine) {
    Logger::getInstance().info("Exited Idle state");
}

// RunningState
void RunningState::enter(TrafficEngine* engine) {
    Logger::getInstance().info("Entered Running state");
}

void RunningState::update(TrafficEngine* engine, double deltaTime) {
    // Engine will handle the actual update logic
}

void RunningState::exit(TrafficEngine* engine) {
    Logger::getInstance().info("Exited Running state");
}

// PausedState
void PausedState::enter(TrafficEngine* engine) {
    Logger::getInstance().info("Entered Paused state");
}

void PausedState::update(TrafficEngine* engine, double deltaTime) {
    // Do nothing while paused
}

void PausedState::exit(TrafficEngine* engine) {
    Logger::getInstance().info("Exited Paused state");
}

// EditingState
void EditingState::enter(TrafficEngine* engine) {
    Logger::getInstance().info("Entered Editing state");
}

void EditingState::update(TrafficEngine* engine, double deltaTime) {
    // Only allow editing operations, no simulation updates
}

void EditingState::exit(TrafficEngine* engine) {
    Logger::getInstance().info("Exited Editing state");
}
