#include "../include/ConfigManager.h"
// #include <filesystem>

// ConfigManager::ConfigManager()
//     : downloadPath("./downloads"),
//       ytdlpPath("yt-dlp"),
//       format(DownloadFormat::MP4),
//       quality(VideoQuality::BEST),
//       maxConcurrentDownloads(3) {}

// bool ConfigManager::validateConfig() const {
//     return std::filesystem::exists(downloadPath);
// }
#include <filesystem>
#include <iostream>

ConfigManager::ConfigManager() {
    // Default values
    downloadPath = std::filesystem::current_path().string();
    format = DownloadFormat::MP4;
    quality = VideoQuality::BEST;
    maxConcurrentDownloads = 3;
    ytdlpPath = "yt-dlp"; // assumes it's in PATH
}

bool ConfigManager::validateConfig() const {
    // Check download path exists or create it
    std::filesystem::path path(downloadPath);
    if (!std::filesystem::exists(path)) {
        try {
            std::filesystem::create_directories(path);
        } catch (const std::exception& e) {
            std::cerr << "⚠ Failed to create download directory: " << e.what() << "\n";
            return false;
        }
    }

    // Check max concurrent downloads
    if (maxConcurrentDownloads < 1 || maxConcurrentDownloads > 10) {
        std::cerr << "⚠ maxConcurrentDownloads must be between 1 and 10\n";
        return false;
    }

    // Check yt-dlp path basic check
    if (ytdlpPath.empty()) {
        std::cerr << "⚠ yt-dlp path is empty\n";
        return false;
    }

    return true;
}
