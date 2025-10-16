#pragma once
#include <string>
#include <atomic>
#include <chrono>
#include <iostream>

enum class TaskStatus {
    PENDING,
    DOWNLOADING,
    COMPLETED,
    FAILED,
    CANCELLED
};

enum class DownloadFormat { MP4, MP3 };
enum class VideoQuality { BEST, Q_1080P, Q_720P, Q_480P, Q_360P };

class DownloadTask {
private:
    std::string url;
    std::string outputPath;
    DownloadFormat format;
    VideoQuality quality;
    std::atomic<TaskStatus> status;
    std::chrono::steady_clock::time_point startTime, endTime;

public:
    DownloadTask(const std::string& url,
                 const std::string& outputPath,
                 DownloadFormat format,
                 VideoQuality quality);

    bool execute(const std::string& ytdlpPath);
    void cancel();
    void printProgress() const;

    TaskStatus getStatus() const { return status; }
    std::string getTitle() const;
    std::string getElapsedTime() const;
};
