#pragma once
#include <string>
#include <fstream>
#include <mutex>

enum class LogLevel { INFO, WARNING, ERROR };

class Logger {
private:
    std::ofstream file;
    std::mutex mtx;
    LogLevel level;

    Logger() = default;

public:
    static Logger& getInstance();
    void initialize(const std::string& filename);
    void setLogLevel(LogLevel lvl);

    void log(LogLevel lvl, const std::string& msg);
    void info(const std::string& msg);
    void warn(const std::string& msg);
    void error(const std::string& msg);
};
