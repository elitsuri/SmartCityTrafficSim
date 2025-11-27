// File: Logger.h
#pragma once

#include <QString>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <mutex>
#include <memory>

enum class LogLevel {
    Debug,
    Info,
    Warning,
    Error
};

class Logger {
public:
    static Logger& getInstance();
    
    void log(LogLevel level, const QString& message);
    void debug(const QString& message);
    void info(const QString& message);
    void warning(const QString& message);
    void error(const QString& message);
    
    void setLogFile(const QString& filename);
    void setMinLevel(LogLevel level);
    
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    
private:
    Logger();
    ~Logger();
    
    QString levelToString(LogLevel level) const;
    
    std::unique_ptr<QFile> logFile;
    std::unique_ptr<QTextStream> logStream;
    LogLevel minLevel = LogLevel::Info;
    std::mutex logMutex;
};
