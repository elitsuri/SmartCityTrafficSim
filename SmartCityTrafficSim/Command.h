// File: Command.h
#pragma once

#include <memory>
#include <QString>
#include <QPointF>

class TrafficEngine;
class Node;

class Command {
public:
    virtual ~Command() = default;
    virtual void execute(TrafficEngine* engine) = 0;
    virtual void undo(TrafficEngine* engine) = 0;
    virtual QString getDescription() const = 0;
};

class AddIntersectionCommand : public Command {
public:
    AddIntersectionCommand(const QPointF& position);
    void execute(TrafficEngine* engine) override;
    void undo(TrafficEngine* engine) override;
    QString getDescription() const override;
    
private:
    QPointF position;
    int createdNodeId;
};

class ChangeLightTimingCommand : public Command {
public:
    ChangeLightTimingCommand(int lightId, int newGreenDuration);
    void execute(TrafficEngine* engine) override;
    void undo(TrafficEngine* engine) override;
    QString getDescription() const override;
    
private:
    int lightId;
    int newGreenDuration;
    int oldGreenDuration;
};

class CreateBusRouteCommand : public Command {
public:
    CreateBusRouteCommand(const QString& routeName);
    void execute(TrafficEngine* engine) override;
    void undo(TrafficEngine* engine) override;
    QString getDescription() const override;
    
private:
    QString routeName;
    int createdRouteId;
};
