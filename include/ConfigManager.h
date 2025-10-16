#pragma once
#include "DownloadTask.h"
#include <string>

class ConfigManager {
private:
    std::string downloadPath;
    std::string ytdlpPath;
    DownloadFormat format;
    VideoQuality quality;
    int maxConcurrentDownloads;

public:
    ConfigManager();

    bool validateConfig() const;

    const std::string& getDownloadPath() const { return downloadPath; }
    void setDownloadPath(const std::string& path) { downloadPath = path; }

    const std::string& getYtdlpPath() const { return ytdlpPath; }

    DownloadFormat getFormat() const { return format; }
    void setFormat(DownloadFormat f) { format = f; }

    VideoQuality getQuality() const { return quality; }
    void setQuality(VideoQuality q) { quality = q; }

    int getMaxConcurrentDownloads() const { return maxConcurrentDownloads; }
    void setMaxConcurrentDownloads(int n) { maxConcurrentDownloads = n; }
};
