// File: TrafficInspector.cpp
#include "TrafficInspector.h"
#include "TrafficEngine.h"
#include "RoadSegment.h"
#include "Node.h"
#include <QHeaderView>
#include <QTabWidget>

TrafficInspector::TrafficInspector(TrafficEngine* engine, QWidget* parent)
    : QWidget(parent), engine(engine) {
    setupUI();
}

void TrafficInspector::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Summary label
    summaryLabel = new QLabel(this);
    summaryLabel->setWordWrap(true);
    summaryLabel->setStyleSheet("QLabel { padding: 5px; background-color: #2a2a2a; border: 1px solid #555; }");
    mainLayout->addWidget(summaryLabel);
    
    // Tab widget for roads and nodes
    QTabWidget* tabWidget = new QTabWidget(this);
    
    // Road table
    roadTable = new QTableWidget(this);
    roadTable->setColumnCount(5);
    roadTable->setHorizontalHeaderLabels({"ID", "From", "To", "Density", "Speed"});
    roadTable->horizontalHeader()->setStretchLastSection(true);
    roadTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    roadTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabWidget->addTab(roadTable, "Roads");
    
    // Node table
    nodeTable = new QTableWidget(this);
    nodeTable->setColumnCount(4);
    nodeTable->setHorizontalHeaderLabels({"ID", "X", "Y", "Traffic Light"});
    nodeTable->horizontalHeader()->setStretchLastSection(true);
    nodeTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    nodeTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabWidget->addTab(nodeTable, "Nodes");
    
    mainLayout->addWidget(tabWidget);
    
    updateData();
}

void TrafficInspector::updateData() {
    updateSummary();
    updateRoadTable();
    updateNodeTable();
}

void TrafficInspector::updateSummary() {
    const auto& vehicles = engine->getVehicles();
    const auto& roads = engine->getRoads();
    const auto& nodes = engine->getNodes();
    
    TrafficStats stats = engine->getCurrentStats();
    
    QString summary = QString(
        "<b>Total Vehicles:</b> %1<br>"
        "<b>Total Roads:</b> %2<br>"
        "<b>Total Nodes:</b> %3<br>"
        "<b>Avg Speed:</b> %4 km/h<br>"
        "<b>Congestion:</b> %5%<br>"
        "<b>Stopped Vehicles:</b> %6"
    ).arg(vehicles.size())
     .arg(roads.size())
     .arg(nodes.size())
     .arg(stats.averageSpeed, 0, 'f', 1)
     .arg(stats.congestionLevel * 100, 0, 'f', 1)
     .arg(stats.stoppedVehicles);
    
    summaryLabel->setText(summary);
}

void TrafficInspector::updateRoadTable() {
    const auto& roads = engine->getRoads();
    
    roadTable->setRowCount(static_cast<int>(roads.size()));
    
    for (size_t i = 0; i < roads.size(); ++i) {
        const auto& road = roads[i];
        
        roadTable->setItem(static_cast<int>(i), 0, 
            new QTableWidgetItem(QString::number(road->getId())));
        
        roadTable->setItem(static_cast<int>(i), 1,
            new QTableWidgetItem(QString::number(road->getFrom()->getId())));
        
        roadTable->setItem(static_cast<int>(i), 2,
            new QTableWidgetItem(QString::number(road->getTo()->getId())));
        
        roadTable->setItem(static_cast<int>(i), 3,
            new QTableWidgetItem(QString::number(road->getDensity() * 100, 'f', 1) + "%"));
        
        roadTable->setItem(static_cast<int>(i), 4,
            new QTableWidgetItem(QString::number(road->getCurrentSpeed(), 'f', 1) + " km/h"));
        
        // Color code by congestion
        QColor rowColor = Qt::white;
        if (road->getDensity() > 0.7) {
            rowColor = QColor(255, 200, 200);
        } else if (road->getDensity() > 0.4) {
            rowColor = QColor(255, 255, 200);
        }
        
        for (int col = 0; col < 5; ++col) {
            if (roadTable->item(static_cast<int>(i), col)) {
                roadTable->item(static_cast<int>(i), col)->setBackground(rowColor);
            }
        }
    }
}

void TrafficInspector::updateNodeTable() {
    const auto& nodes = engine->getNodes();
    
    nodeTable->setRowCount(static_cast<int>(nodes.size()));
    
    for (size_t i = 0; i < nodes.size(); ++i) {
        const auto& node = nodes[i];
        
        nodeTable->setItem(static_cast<int>(i), 0,
            new QTableWidgetItem(QString::number(node->getId())));
        
        nodeTable->setItem(static_cast<int>(i), 1,
            new QTableWidgetItem(QString::number(node->getPosition().x(), 'f', 0)));
        
        nodeTable->setItem(static_cast<int>(i), 2,
            new QTableWidgetItem(QString::number(node->getPosition().y(), 'f', 0)));
        
        nodeTable->setItem(static_cast<int>(i), 3,
            new QTableWidgetItem(node->hasTrafficLight() ? "Yes" : "No"));
    }
}
