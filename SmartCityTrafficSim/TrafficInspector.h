// File: TrafficInspector.h
#pragma once

#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <memory>

class TrafficEngine;

class TrafficInspector : public QWidget {
    Q_OBJECT
    
public:
    explicit TrafficInspector(TrafficEngine* engine, QWidget* parent = nullptr);
    
public slots:
    void updateData();
    
private:
    TrafficEngine* engine;
    
    QTableWidget* roadTable;
    QTableWidget* nodeTable;
    QLabel* summaryLabel;
    
    void setupUI();
    void updateRoadTable();
    void updateNodeTable();
    void updateSummary();
};
