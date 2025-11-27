// File: MainWindow.h
#pragma once

#include <QMainWindow>
#include <QTimer>
#include <QDockWidget>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QLabel>
#include <QComboBox>
#include <QPushButton>
#include <memory>
#include "MapFactory.h"

class TrafficEngine;
class MapView;
class TrafficInspector;
class ControlPanel;
struct TrafficStats;

class MainWindow : public QMainWindow {
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();
    
protected:
    void closeEvent(QCloseEvent* event) override;
    
private slots:
    void onNewSimulation();
    void onLoadScenario(int index);
    void onSaveSimulation();
    void onExit();
    
    void onZoomIn();
    void onZoomOut();
    void onResetZoom();
    void onToggleHeatmap();
    
    void onPlay();
    void onPause();
    void onStop();
    void onSpeedChanged(int index);
    
    void onTrafficUpdated();
    void onStatisticsUpdated(const TrafficStats& stats);
    void onIncidentOccurred(const QString& description);
    void onSimulationStateChanged(const QString& newState);
    
    void updateStatusBar();
    
private:
    void createMenus();
    void createToolbars();
    void createDockWidgets();
    void connectSignals();
    void setupEngine();
    
    // Core components
    std::unique_ptr<TrafficEngine> engine;
    
    // Central widget
    MapView* mapView;
    
    // Dock widgets
    QDockWidget* inspectorDock;
    TrafficInspector* trafficInspector;
    
    QDockWidget* controlDock;
    ControlPanel* controlPanel;
    
    // Menus
    QMenu* fileMenu;
    QMenu* viewMenu;
    QMenu* simulationMenu;
    QMenu* helpMenu;
    
    // Toolbars
    QToolBar* mainToolBar;
    
    // Toolbar widgets
    QComboBox* scenarioCombo;
    QPushButton* playButton;
    QPushButton* pauseButton;
    QPushButton* stopButton;
    QComboBox* speedCombo;
    
    // Status bar
    QLabel* stateLabel;
    QLabel* timeLabel;
    QLabel* vehicleCountLabel;
    QLabel* congestionLabel;
    
    // State
    bool heatmapEnabled;
};
