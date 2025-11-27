// File: MainWindow.cpp
#include "MainWindow.h"
#include "TrafficEngine.h"
#include "MapView.h"
#include "TrafficInspector.h"
#include "ControlPanel.h"
#include "Logger.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QCloseEvent>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), heatmapEnabled(false) {
    
    setWindowTitle("Smart City Traffic Simulator");
    resize(1400, 900);
    
    // Create engine
    setupEngine();
    
    // Create central view
    mapView = new MapView(engine.get(), this);
    setCentralWidget(mapView);
    
    // Create UI components
    createMenus();
    createToolbars();
    createDockWidgets();
    connectSignals();
    
    // Initialize status bar
    updateStatusBar();
    
    Logger::getInstance().info("MainWindow initialized");
}

MainWindow::~MainWindow() {
}

void MainWindow::setupEngine() {
    engine = std::make_unique<TrafficEngine>();
    engine->initialize(ScenarioType::CityCenter);
}

void MainWindow::createMenus() {
    // File Menu
    fileMenu = menuBar()->addMenu(tr("&File"));
    
    QAction* newAction = fileMenu->addAction(tr("&New Simulation"));
    newAction->setShortcut(QKeySequence::New);
    connect(newAction, &QAction::triggered, this, &MainWindow::onNewSimulation);
    
    QAction* saveAction = fileMenu->addAction(tr("&Save"));
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveSimulation);
    
    fileMenu->addSeparator();
    
    QAction* exitAction = fileMenu->addAction(tr("E&xit"));
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &MainWindow::onExit);
    
    // View Menu
    viewMenu = menuBar()->addMenu(tr("&View"));
    
    QAction* zoomInAction = viewMenu->addAction(tr("Zoom &In"));
    zoomInAction->setShortcut(QKeySequence::ZoomIn);
    connect(zoomInAction, &QAction::triggered, this, &MainWindow::onZoomIn);
    
    QAction* zoomOutAction = viewMenu->addAction(tr("Zoom &Out"));
    zoomOutAction->setShortcut(QKeySequence::ZoomOut);
    connect(zoomOutAction, &QAction::triggered, this, &MainWindow::onZoomOut);
    
    QAction* resetZoomAction = viewMenu->addAction(tr("&Reset Zoom"));
    connect(resetZoomAction, &QAction::triggered, this, &MainWindow::onResetZoom);
    
    viewMenu->addSeparator();
    
    QAction* heatmapAction = viewMenu->addAction(tr("Toggle &Heatmap"));
    heatmapAction->setCheckable(true);
    connect(heatmapAction, &QAction::triggered, this, &MainWindow::onToggleHeatmap);
    
    // Simulation Menu
    simulationMenu = menuBar()->addMenu(tr("&Simulation"));
    
    QAction* playAction = simulationMenu->addAction(tr("&Play"));
    playAction->setShortcut(Qt::Key_Space);
    connect(playAction, &QAction::triggered, this, &MainWindow::onPlay);
    
    QAction* pauseAction = simulationMenu->addAction(tr("P&ause"));
    pauseAction->setShortcut(Qt::Key_P);
    connect(pauseAction, &QAction::triggered, this, &MainWindow::onPause);
    
    QAction* stopAction = simulationMenu->addAction(tr("&Stop"));
    stopAction->setShortcut(Qt::Key_S);
    connect(stopAction, &QAction::triggered, this, &MainWindow::onStop);
    
    // Help Menu
    helpMenu = menuBar()->addMenu(tr("&Help"));
    
    QAction* aboutAction = helpMenu->addAction(tr("&About"));
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, tr("About Smart City Traffic Simulator"),
            tr("Smart City Traffic Simulator v1.0\n\n"
               "A sophisticated real-time traffic management simulation\n"
               "Built with C++17 and Qt 6"));
    });
}

void MainWindow::createToolbars() {
    mainToolBar = addToolBar(tr("Main Toolbar"));
    mainToolBar->setMovable(false);
    
    // Scenario selector
    mainToolBar->addWidget(new QLabel(tr(" Scenario: ")));
    scenarioCombo = new QComboBox();
    scenarioCombo->addItem(tr("City Center"), static_cast<int>(ScenarioType::CityCenter));
    scenarioCombo->addItem(tr("Industrial Area"), static_cast<int>(ScenarioType::IndustrialArea));
    scenarioCombo->addItem(tr("Suburbs"), static_cast<int>(ScenarioType::Suburbs));
    scenarioCombo->addItem(tr("Mixed"), static_cast<int>(ScenarioType::Mixed));
    connect(scenarioCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onLoadScenario);
    mainToolBar->addWidget(scenarioCombo);
    
    mainToolBar->addSeparator();
    
    // Playback controls
    playButton = new QPushButton(tr("▶ Play"));
    connect(playButton, &QPushButton::clicked, this, &MainWindow::onPlay);
    mainToolBar->addWidget(playButton);
    
    pauseButton = new QPushButton(tr("⏸ Pause"));
    connect(pauseButton, &QPushButton::clicked, this, &MainWindow::onPause);
    mainToolBar->addWidget(pauseButton);
    
    stopButton = new QPushButton(tr("⏹ Stop"));
    connect(stopButton, &QPushButton::clicked, this, &MainWindow::onStop);
    mainToolBar->addWidget(stopButton);
    
    mainToolBar->addSeparator();
    
    // Speed control
    mainToolBar->addWidget(new QLabel(tr(" Speed: ")));
    speedCombo = new QComboBox();
    speedCombo->addItem(tr("0.5x"), 0.5);
    speedCombo->addItem(tr("1x"), 1.0);
    speedCombo->addItem(tr("2x"), 2.0);
    speedCombo->addItem(tr("4x"), 4.0);
    speedCombo->setCurrentIndex(1);
    connect(speedCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onSpeedChanged);
    mainToolBar->addWidget(speedCombo);
}

void MainWindow::createDockWidgets() {
    // Traffic Inspector Dock
    inspectorDock = new QDockWidget(tr("Traffic Inspector"), this);
    trafficInspector = new TrafficInspector(engine.get(), inspectorDock);
    inspectorDock->setWidget(trafficInspector);
    inspectorDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    addDockWidget(Qt::RightDockWidgetArea, inspectorDock);
    
    // Control Panel Dock
    controlDock = new QDockWidget(tr("Control Panel"), this);
    controlPanel = new ControlPanel(engine.get(), controlDock);
    controlDock->setWidget(controlPanel);
    controlDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    addDockWidget(Qt::RightDockWidgetArea, controlDock);
    
    // Status Bar
    stateLabel = new QLabel(tr("State: Idle"));
    timeLabel = new QLabel(tr("Time: 0s"));
    vehicleCountLabel = new QLabel(tr("Vehicles: 0"));
    congestionLabel = new QLabel(tr("Congestion: 0%"));
    
    statusBar()->addWidget(stateLabel);
    statusBar()->addWidget(timeLabel);
    statusBar()->addWidget(vehicleCountLabel);
    statusBar()->addWidget(congestionLabel);
}

void MainWindow::connectSignals() {
    connect(engine.get(), &TrafficEngine::trafficUpdated,
            this, &MainWindow::onTrafficUpdated);
    connect(engine.get(), &TrafficEngine::statisticsUpdated,
            this, &MainWindow::onStatisticsUpdated);
    connect(engine.get(), &TrafficEngine::incidentOccurred,
            this, &MainWindow::onIncidentOccurred);
    connect(engine.get(), &TrafficEngine::simulationStateChanged,
            this, &MainWindow::onSimulationStateChanged);
}

void MainWindow::onNewSimulation() {
    engine->stop();
    engine->reset();
    engine->initialize(static_cast<ScenarioType>(scenarioCombo->currentData().toInt()));
    mapView->update();
}

void MainWindow::onLoadScenario(int index) {
    ScenarioType scenario = static_cast<ScenarioType>(scenarioCombo->itemData(index).toInt());
    engine->stop();
    engine->initialize(scenario);
    mapView->update();
}

void MainWindow::onSaveSimulation() {
    QMessageBox::information(this, tr("Save"), tr("Save functionality not implemented yet"));
}

void MainWindow::onExit() {
    close();
}

void MainWindow::onZoomIn() {
    mapView->zoomIn();
}

void MainWindow::onZoomOut() {
    mapView->zoomOut();
}

void MainWindow::onResetZoom() {
    mapView->resetZoom();
}

void MainWindow::onToggleHeatmap() {
    heatmapEnabled = !heatmapEnabled;
    mapView->setHeatmapEnabled(heatmapEnabled);
}

void MainWindow::onPlay() {
    QString currentState = engine->getCurrentStateName();
    if (currentState == "Idle" || currentState == "Paused") {
        engine->start();
    } else if (currentState == "Running") {
        // Already running
    }
}

void MainWindow::onPause() {
    engine->pause();
}

void MainWindow::onStop() {
    engine->stop();
}

void MainWindow::onSpeedChanged(int index) {
    double speed = speedCombo->itemData(index).toDouble();
    engine->setSimulationSpeed(speed);
}

void MainWindow::onTrafficUpdated() {
    mapView->update();
    trafficInspector->updateData();
    updateStatusBar();
}

void MainWindow::onStatisticsUpdated(const TrafficStats& stats) {
    // Update will be done in updateStatusBar
}

void MainWindow::onIncidentOccurred(const QString& description) {
    statusBar()->showMessage(tr("Incident: ") + description, 5000);
}

void MainWindow::onSimulationStateChanged(const QString& newState) {
    stateLabel->setText(tr("State: ") + newState);
}

void MainWindow::updateStatusBar() {
    timeLabel->setText(QString("Time: %1s").arg(
        static_cast<int>(engine->getSimulationTime())));
    
    vehicleCountLabel->setText(QString("Vehicles: %1").arg(
        engine->getVehicles().size()));
    
    TrafficStats stats = engine->getCurrentStats();
    congestionLabel->setText(QString("Congestion: %1%").arg(
        static_cast<int>(stats.congestionLevel * 100)));
}

void MainWindow::closeEvent(QCloseEvent* event) {
    engine->stop();
    event->accept();
}
