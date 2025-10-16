#pragma once
#include "DownloadTask.h"
#include "ThreadPool.h"
#include "PlaylistParser.h"
#include "ConfigManager.h"
#include "Logger.h"
#include <vector>
#include <memory>
#include <future>
#include <mutex>

class YouTubeDownloader {
private:
    ConfigManager config;
    std::unique_ptr<ThreadPool> threadPool;
    std::unique_ptr<PlaylistParser> playlistParser;
    std::vector<std::shared_ptr<DownloadTask>> tasks;
    std::unordered_map<std::shared_ptr<DownloadTask>, std::future<bool>> futures;
    std::mutex tasksMutex;

    bool checkYtdlpInstallation();

public:
    YouTubeDownloader();
    ~YouTubeDownloader();

    bool initialize();
    void displayWelcome() const;
    void displayMenu() const;
    void configure();

    void addDownload(const std::string& url);
    void addPlaylistDownload(const std::string& playlistUrl);
    void startDownloads();
    void cancelDownload(size_t index);
    void cancelAllDownloads();

    void displayProgress();
    void displayHistory();
    void waitForCompletion();

    void run();
};
