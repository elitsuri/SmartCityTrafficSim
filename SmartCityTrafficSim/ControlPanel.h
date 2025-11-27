// File: ControlPanel.h
#pragma once

#include <QWidget>
#include <QSlider>
#include <QPushButton>
#include <QLabel>
#include <QSpinBox>
#include <QComboBox>
#include <QVBoxLayout>

class TrafficEngine;

class ControlPanel : public QWidget {
    Q_OBJECT
    
public:
    explicit ControlPanel(TrafficEngine* engine, QWidget* parent = nullptr);
    
private slots:
    void onAddVehicles();
    void onOptimizeTraffic();
    void onPathStrategyChanged(int index);
    
private:
    TrafficEngine* engine;
    
    QSpinBox* vehicleCountSpin;
    QPushButton* addVehicleButton;
    QPushButton* optimizeButton;
    QComboBox* strategyCombo;
    QLabel* infoLabel;
    
    void setupUI();
};
