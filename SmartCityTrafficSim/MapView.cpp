// File: MapView.cpp
#include "MapView.h"
#include "TrafficEngine.h"
#include "Node.h"
#include "RoadSegment.h"
#include "Vehicle.h"
#include "TrafficLight.h"
#include "GlobalConfig.h"
#include <QPainter>
#include <QBrush>
#include <QPen>
#include <QtMath>

MapView::MapView(TrafficEngine* engine, QWidget* parent)
    : QGraphicsView(parent), engine(engine), currentZoom(1.0),
      isPanning(false), heatmapEnabled(false) {
    
    scene = new QGraphicsScene(this);
    setScene(scene);
    
    setupScene();
    
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setOptimizationFlag(QGraphicsView::DontAdjustForAntialiasing, false);
    
    setDragMode(QGraphicsView::NoDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    
    auto& config = GlobalConfig::getInstance();
    setBackgroundBrush(QBrush(config.backgroundColor));
}

MapView::~MapView() {
}

void MapView::setupScene() {
    auto& config = GlobalConfig::getInstance();
    scene->setSceneRect(0, 0, config.mapWidth, config.mapHeight);
}

void MapView::updateScene() {
    viewport()->update();
}

void MapView::drawBackground(QPainter* painter, const QRectF& rect) {
    QGraphicsView::drawBackground(painter, rect);
    
    painter->setRenderHint(QPainter::Antialiasing);
    
    // Render in order: roads, heatmap, nodes, vehicles, traffic lights
    renderRoads(painter);
    
    if (heatmapEnabled) {
        renderHeatmap(painter);
    }
    
    renderNodes(painter);
    renderVehicles(painter);
    renderTrafficLights(painter);
}

void MapView::renderRoads(QPainter* painter) {
    auto& config = GlobalConfig::getInstance();
    const auto& roads = engine->getRoads();
    
    for (const auto& road : roads) {
        QPointF p1 = road->getFrom()->getPosition();
        QPointF p2 = road->getTo()->getPosition();
        
        // Determine road width based on lanes
        double roadWidth = 4.0 + road->getLanes() * 2.0;
        
        // Color based on congestion
        QColor roadColor = config.roadColor;
        if (road->isCongested()) {
            roadColor = QColor(120, 60, 60); // Reddish for congested
        }
        
        QPen pen(roadColor);
        pen.setWidthF(roadWidth);
        pen.setCapStyle(Qt::RoundCap);
        painter->setPen(pen);
        
        painter->drawLine(p1, p2);
        
        // Draw direction arrow
        QPointF direction = p2 - p1;
        double length = std::sqrt(direction.x() * direction.x() + direction.y() * direction.y());
        if (length > 0) {
            direction /= length;
            QPointF midPoint = (p1 + p2) / 2.0;
            QPointF arrowTip = midPoint + direction * 10;
            QPointF arrowLeft = midPoint + QPointF(-direction.y(), direction.x()) * 5 - direction * 5;
            QPointF arrowRight = midPoint + QPointF(direction.y(), -direction.x()) * 5 - direction * 5;
            
            QPen arrowPen(QColor(100, 100, 100, 150));
            arrowPen.setWidthF(1.5);
            painter->setPen(arrowPen);
            
            painter->drawLine(arrowLeft, arrowTip);
            painter->drawLine(arrowRight, arrowTip);
        }
    }
}

void MapView::renderNodes(QPainter* painter) {
    auto& config = GlobalConfig::getInstance();
    const auto& nodes = engine->getNodes();
    
    for (const auto& node : nodes) {
        QPointF pos = node->getPosition();
        
        // Draw intersection
        double nodeSize = 8.0;
        if (node->hasTrafficLight()) {
            nodeSize = 12.0;
        }
        
        QColor nodeColor = config.intersectionColor;
        painter->setPen(Qt::NoPen);
        painter->setBrush(QBrush(nodeColor));
        painter->drawEllipse(pos, nodeSize, nodeSize);
        
        // Highlight if has traffic light
        if (node->hasTrafficLight()) {
            QPen highlightPen(QColor(255, 255, 0, 100));
            highlightPen.setWidthF(2.0);
            painter->setPen(highlightPen);
            painter->setBrush(Qt::NoBrush);
            painter->drawEllipse(pos, nodeSize + 2, nodeSize + 2);
        }
    }
}

void MapView::renderVehicles(QPainter* painter) {
    const auto& vehicles = engine->getVehicles();
    
    for (const auto& vehicle : vehicles) {
        QPointF pos = vehicle->getPosition();
        QColor color = getVehicleColor(vehicle);
        
        double size = 6.0;
        if (vehicle->getType() == VehicleType::Bus || vehicle->getType() == VehicleType::Tram) {
            size = 8.0;
        }
        
        painter->setPen(Qt::NoPen);
        painter->setBrush(QBrush(color));
        
        if (vehicle->isEmergency()) {
            // Draw pulsing effect for emergency vehicles
            painter->drawEllipse(pos, size + 2, size + 2);
        }
        
        painter->drawEllipse(pos, size, size);
        
        // Draw speed indicator
        if (vehicle->getSpeed() > 1.0) {
            QPen speedPen(color.lighter(150));
            speedPen.setWidthF(1.0);
            painter->setPen(speedPen);
            painter->drawLine(pos, pos + QPointF(0, -10));
        }
    }
}

void MapView::renderTrafficLights(QPainter* painter) {
    const auto& lights = engine->getTrafficLights();
    
    for (const auto& light : lights) {
        QPointF pos = light->getNode()->getPosition();
        QColor lightColor = getLightColor(light);
        
        // Draw traffic light
        double lightSize = 5.0;
        painter->setPen(QPen(Qt::black, 1));
        painter->setBrush(QBrush(lightColor));
        painter->drawRect(QRectF(pos.x() - lightSize, pos.y() - 15, 
                                 lightSize * 2, lightSize * 2));
    }
}

void MapView::renderHeatmap(QPainter* painter) {
    const auto& roads = engine->getRoads();
    
    painter->setOpacity(0.4);
    
    for (const auto& road : roads) {
        QPointF p1 = road->getFrom()->getPosition();
        QPointF p2 = road->getTo()->getPosition();
        
        QColor heatColor = getHeatmapColor(road->getDensity());
        
        QPen heatPen(heatColor);
        heatPen.setWidthF(8.0);
        heatPen.setCapStyle(Qt::RoundCap);
        painter->setPen(heatPen);
        
        painter->drawLine(p1, p2);
    }
    
    painter->setOpacity(1.0);
}

QColor MapView::getHeatmapColor(double density) const {
    auto& config = GlobalConfig::getInstance();
    
    if (density < 0.3) {
        return config.heatmapGreen;
    } else if (density < 0.7) {
        return config.heatmapYellow;
    } else {
        return config.heatmapRed;
    }
}

QColor MapView::getVehicleColor(const std::shared_ptr<Vehicle>& vehicle) const {
    auto& config = GlobalConfig::getInstance();
    
    switch (vehicle->getType()) {
        case VehicleType::Car:
            return config.vehicleColor;
        case VehicleType::Bus:
            return config.busColor;
        case VehicleType::Tram:
            return QColor(100, 200, 255);
        case VehicleType::Emergency:
            return config.emergencyColor;
    }
    return config.vehicleColor;
}

QColor MapView::getLightColor(const std::shared_ptr<TrafficLight>& light) const {
    switch (light->getState()) {
        case LightState::Green:
            return QColor(0, 255, 0);
        case LightState::Yellow:
            return QColor(255, 255, 0);
        case LightState::Red:
            return QColor(255, 0, 0);
    }
    return QColor(128, 128, 128);
}

void MapView::zoomIn() {
    currentZoom *= 1.2;
    scale(1.2, 1.2);
}

void MapView::zoomOut() {
    currentZoom /= 1.2;
    scale(1.0 / 1.2, 1.0 / 1.2);
}

void MapView::resetZoom() {
    resetTransform();
    currentZoom = 1.0;
}

void MapView::setHeatmapEnabled(bool enabled) {
    heatmapEnabled = enabled;
    viewport()->update();
}

void MapView::wheelEvent(QWheelEvent* event) {
    if (event->angleDelta().y() > 0) {
        zoomIn();
    } else {
        zoomOut();
    }
    event->accept();
}

void MapView::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::RightButton) {
        isPanning = true;
        lastPanPoint = event->pos();
        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }
    
    QGraphicsView::mousePressEvent(event);
}

void MapView::mouseMoveEvent(QMouseEvent* event) {
    if (isPanning) {
        QPoint delta = event->pos() - lastPanPoint;
        lastPanPoint = event->pos();
        
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        
        event->accept();
        return;
    }
    
    QGraphicsView::mouseMoveEvent(event);
}

void MapView::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::RightButton) {
        isPanning = false;
        setCursor(Qt::ArrowCursor);
        event->accept();
        return;
    }
    
    QGraphicsView::mouseReleaseEvent(event);
}
