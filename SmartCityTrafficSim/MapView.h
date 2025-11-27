// File: MapView.h
#pragma once

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QScrollBar>
#include <memory>

class TrafficEngine;
class Node;
class RoadSegment;
class Vehicle;
class TrafficLight;

class MapView : public QGraphicsView {
    Q_OBJECT
    
public:
    explicit MapView(TrafficEngine* engine, QWidget* parent = nullptr);
    ~MapView();
    
    void zoomIn();
    void zoomOut();
    void resetZoom();
    
    void setHeatmapEnabled(bool enabled);
    bool isHeatmapEnabled() const { return heatmapEnabled; }
    
protected:
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void drawBackground(QPainter* painter, const QRectF& rect) override;
    
public slots:
    void updateScene();
    
private:
    TrafficEngine* engine;
    QGraphicsScene* scene;
    
    double currentZoom;
    bool isPanning;
    QPoint lastPanPoint;
    bool heatmapEnabled;
    
    void setupScene();
    void renderMap();
    void renderRoads(QPainter* painter);
    void renderNodes(QPainter* painter);
    void renderVehicles(QPainter* painter);
    void renderTrafficLights(QPainter* painter);
    void renderHeatmap(QPainter* painter);
    
    QColor getHeatmapColor(double density) const;
    QColor getVehicleColor(const std::shared_ptr<Vehicle>& vehicle) const;
    QColor getLightColor(const std::shared_ptr<TrafficLight>& light) const;
};
