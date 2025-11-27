// File: main.cpp
#include <QApplication>
#include "MainWindow.h"
#include "Logger.h"
#include "GlobalConfig.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    app.setApplicationName("Smart City Traffic Simulator");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("SmartCity");
    
    // Initialize logger
    Logger::getInstance().setMinLevel(LogLevel::Info);
    Logger::getInstance().info("Application started");
    
    // Load global configuration
    auto& config = GlobalConfig::getInstance();
    Logger::getInstance().info(QString("Configuration loaded - Grid size: %1").arg(config.gridSize));
    
    // Create and show main window
    MainWindow mainWindow;
    mainWindow.show();
    
    Logger::getInstance().info("Main window displayed");
    
    int result = app.exec();
    
    Logger::getInstance().info("Application terminated");
    return result;
}
