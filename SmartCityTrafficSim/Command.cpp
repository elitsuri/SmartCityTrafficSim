// File: Command.cpp
#include "Command.h"
#include "TrafficEngine.h"
#include "Logger.h"

// AddIntersectionCommand
AddIntersectionCommand::AddIntersectionCommand(const QPointF& position)
    : position(position), createdNodeId(-1) {
}

void AddIntersectionCommand::execute(TrafficEngine* engine) {
    // Implementation would add intersection to engine
    Logger::getInstance().info("Executing AddIntersectionCommand");
    // createdNodeId = engine->addIntersection(position);
}

void AddIntersectionCommand::undo(TrafficEngine* engine) {
    Logger::getInstance().info("Undoing AddIntersectionCommand");
    // engine->removeIntersection(createdNodeId);
}

QString AddIntersectionCommand::getDescription() const {
    return QString("Add Intersection at (%1, %2)").arg(position.x()).arg(position.y());
}

// ChangeLightTimingCommand
ChangeLightTimingCommand::ChangeLightTimingCommand(int lightId, int newGreenDuration)
    : lightId(lightId), newGreenDuration(newGreenDuration), oldGreenDuration(0) {
}

void ChangeLightTimingCommand::execute(TrafficEngine* engine) {
    Logger::getInstance().info(QString("Changing light %1 timing to %2ms").arg(lightId).arg(newGreenDuration));
    // oldGreenDuration = engine->getLightGreenDuration(lightId);
    // engine->setLightGreenDuration(lightId, newGreenDuration);
}

void ChangeLightTimingCommand::undo(TrafficEngine* engine) {
    Logger::getInstance().info(QString("Restoring light %1 timing to %2ms").arg(lightId).arg(oldGreenDuration));
    // engine->setLightGreenDuration(lightId, oldGreenDuration);
}

QString ChangeLightTimingCommand::getDescription() const {
    return QString("Change Light %1 Timing").arg(lightId);
}

// CreateBusRouteCommand
CreateBusRouteCommand::CreateBusRouteCommand(const QString& routeName)
    : routeName(routeName), createdRouteId(-1) {
}

void CreateBusRouteCommand::execute(TrafficEngine* engine) {
    Logger::getInstance().info(QString("Creating bus route: %1").arg(routeName));
    // createdRouteId = engine->createBusRoute(routeName);
}

void CreateBusRouteCommand::undo(TrafficEngine* engine) {
    Logger::getInstance().info(QString("Removing bus route: %1").arg(routeName));
    // engine->removeBusRoute(createdRouteId);
}

QString CreateBusRouteCommand::getDescription() const {
    return QString("Create Bus Route: %1").arg(routeName);
}
