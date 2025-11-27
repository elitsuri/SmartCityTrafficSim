// File: SimulationState.h
#pragma once

#include <memory>
#include <QString>

class TrafficEngine;

class SimulationState {
public:
    virtual ~SimulationState() = default;
    
    virtual void enter(TrafficEngine* engine) = 0;
    virtual void update(TrafficEngine* engine, double deltaTime) = 0;
    virtual void exit(TrafficEngine* engine) = 0;
    
    virtual QString getName() const = 0;
};

class IdleState : public SimulationState {
public:
    void enter(TrafficEngine* engine) override;
    void update(TrafficEngine* engine, double deltaTime) override;
    void exit(TrafficEngine* engine) override;
    QString getName() const override { return "Idle"; }
};

class RunningState : public SimulationState {
public:
    void enter(TrafficEngine* engine) override;
    void update(TrafficEngine* engine, double deltaTime) override;
    void exit(TrafficEngine* engine) override;
    QString getName() const override { return "Running"; }
};

class PausedState : public SimulationState {
public:
    void enter(TrafficEngine* engine) override;
    void update(TrafficEngine* engine, double deltaTime) override;
    void exit(TrafficEngine* engine) override;
    QString getName() const override { return "Paused"; }
};

class EditingState : public SimulationState {
public:
    void enter(TrafficEngine* engine) override;
    void update(TrafficEngine* engine, double deltaTime) override;
    void exit(TrafficEngine* engine) override;
    QString getName() const override { return "Editing"; }
};
