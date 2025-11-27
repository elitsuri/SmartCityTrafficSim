// File: ControlPanel.cpp
#include "ControlPanel.h"
#include "TrafficEngine.h"
#include <QGroupBox>
#include <QMessageBox>

ControlPanel::ControlPanel(TrafficEngine* engine, QWidget* parent)
    : QWidget(parent), engine(engine) {
    setupUI();
}

void ControlPanel::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Vehicle Control Group
    QGroupBox* vehicleGroup = new QGroupBox("Vehicle Control", this);
    QVBoxLayout* vehicleLayout = new QVBoxLayout(vehicleGroup);
    
    QLabel* label1 = new QLabel("Add Vehicles:", vehicleGroup);
    vehicleLayout->addWidget(label1);
    
    vehicleCountSpin = new QSpinBox(vehicleGroup);
    vehicleCountSpin->setRange(1, 100);
    vehicleCountSpin->setValue(10);
    vehicleLayout->addWidget(vehicleCountSpin);
    
    addVehicleButton = new QPushButton("Add Vehicles", vehicleGroup);
    connect(addVehicleButton, &QPushButton::clicked, this, &ControlPanel::onAddVehicles);
    vehicleLayout->addWidget(addVehicleButton);
    
    mainLayout->addWidget(vehicleGroup);
    
    // Path Strategy Group
    QGroupBox* strategyGroup = new QGroupBox("Path Strategy", this);
    QVBoxLayout* strategyLayout = new QVBoxLayout(strategyGroup);
    
    QLabel* label2 = new QLabel("Routing Strategy:", strategyGroup);
    strategyLayout->addWidget(label2);
    
    strategyCombo = new QComboBox(strategyGroup);
    strategyCombo->addItem("Shortest Path", static_cast<int>(PathStrategy::Shortest));
    strategyCombo->addItem("Fastest Path", static_cast<int>(PathStrategy::Fastest));
    strategyCombo->addItem("Eco-Friendly", static_cast<int>(PathStrategy::EcoFriendly));
    strategyCombo->setCurrentIndex(1); // Default to Fastest
    connect(strategyCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ControlPanel::onPathStrategyChanged);
    strategyLayout->addWidget(strategyCombo);
    
    mainLayout->addWidget(strategyGroup);
    
    // Optimization Group
    QGroupBox* optimizeGroup = new QGroupBox("Traffic Optimization", this);
    QVBoxLayout* optimizeLayout = new QVBoxLayout(optimizeGroup);
    
    optimizeButton = new QPushButton("Optimize Traffic Lights", optimizeGroup);
    connect(optimizeButton, &QPushButton::clicked, this, &ControlPanel::onOptimizeTraffic);
    optimizeLayout->addWidget(optimizeButton);
    
    mainLayout->addWidget(optimizeGroup);
    
    // Info Label
    infoLabel = new QLabel(this);
    infoLabel->setWordWrap(true);
    infoLabel->setStyleSheet("QLabel { padding: 10px; background-color: #2a2a2a; border: 1px solid #555; }");
    infoLabel->setText(
        "<b>Controls:</b><br>"
        "- Add vehicles to increase traffic<br>"
        "- Change routing strategy<br>"
        "- Optimize traffic light timing"
    );
    mainLayout->addWidget(infoLabel);
    
    mainLayout->addStretch();
}

void ControlPanel::onAddVehicles() {
    int count = vehicleCountSpin->value();
    engine->addVehicle(count);
    
    infoLabel->setText(QString("Added %1 vehicles to simulation").arg(count));
}

void ControlPanel::onOptimizeTraffic() {
    QMessageBox::information(this, "Optimization",
        "Traffic light optimization would be applied here.\n"
        "This feature analyzes current congestion patterns\n"
        "and adjusts light timings for optimal flow.");
}

void ControlPanel::onPathStrategyChanged(int index) {
    PathStrategy strategy = static_cast<PathStrategy>(strategyCombo->itemData(index).toInt());
    engine->setPathStrategy(strategy);
    
    QString strategyName = strategyCombo->currentText();
    infoLabel->setText(QString("Changed routing strategy to: %1").arg(strategyName));
}
