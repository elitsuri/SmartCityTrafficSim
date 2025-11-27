// File: Logger.cpp
#include "Logger.h"
#include <iostream>

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

Logger::Logger() {
    setLogFile("SmartCityTrafficSim.log");
}

Logger::~Logger() {
    if (logStream) {
        logStream->flush();
    }
}

void Logger::setLogFile(const QString& filename) {
    std::lock_guard<std::mutex> lock(logMutex);
    
    logFile = std::make_unique<QFile>(filename);
    if (logFile->open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        logStream = std::make_unique<QTextStream>(logFile.get());
    }
}

void Logger::setMinLevel(LogLevel level) {
    std::lock_guard<std::mutex> lock(logMutex);
    minLevel = level;
}

QString Logger::levelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::Debug: return "DEBUG";
        case LogLevel::Info: return "INFO";
        case LogLevel::Warning: return "WARNING";
        case LogLevel::Error: return "ERROR";
    }
    return "UNKNOWN";
}

void Logger::log(LogLevel level, const QString& message) {
    if (level < minLevel) {
        return;
    }
    
    std::lock_guard<std::mutex> lock(logMutex);
    
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    QString logMessage = QString("[%1] [%2] %3").arg(timestamp, levelToString(level), message);
    
    // Console output
    std::cout << logMessage.toStdString() << std::endl;
    
    // File output
    if (logStream) {
        *logStream << logMessage << "\n";
        logStream->flush();
    }
}

void Logger::debug(const QString& message) {
    log(LogLevel::Debug, message);
}

void Logger::info(const QString& message) {
    log(LogLevel::Info, message);
}

void Logger::warning(const QString& message) {
    log(LogLevel::Warning, message);
}

void Logger::error(const QString& message) {
    log(LogLevel::Error, message);
}
