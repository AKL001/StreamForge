#include "../include/Logger.h"
#include <iostream>
#include <ctime>

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

void Logger::initialize(const std::string& filename) {
    std::lock_guard<std::mutex> lock(mtx);
    file.open(filename, std::ios::app);
}

void Logger::setLogLevel(LogLevel lvl) {
    level = lvl;
}

void Logger::log(LogLevel lvl, const std::string& msg) {
    if(!file.is_open()) return;

    std::lock_guard<std::mutex> lock(mtx);
    std::time_t now = std::time(nullptr);
    file << std::ctime(&now) << " ";
    switch(lvl) {
        case LogLevel::INFO: file << "[INFO] "; break;
        case LogLevel::WARNING: file << "[WARN] "; break;
        case LogLevel::ERROR: file << "[ERROR] "; break;
    }
    file << msg << "\n";
}

void Logger::info(const std::string& msg) { log(LogLevel::INFO, msg); }
void Logger::warn(const std::string& msg) { log(LogLevel::WARNING, msg); }
void Logger::error(const std::string& msg) { log(LogLevel::ERROR, msg); }
