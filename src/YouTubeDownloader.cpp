#include "../include/YouTubeDownloader.h"
#include <iostream>
#include <cstdlib>

YouTubeDownloader::YouTubeDownloader() {
}

YouTubeDownloader::~YouTubeDownloader() {
    cancelAllDownloads();
}

void YouTubeDownloader::displayWelcome() const {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════╗\n";
    std::cout << "║     YouTube Downloader v1.0.0              ║\n";
    std::cout << "║     Multi-threaded MP3/MP4 Downloader      ║\n";
    std::cout << "╚════════════════════════════════════════════╝\n";
    std::cout << "\n";
}

void YouTubeDownloader::displayMenu() const {
    std::cout << "\n╔════════════════════════════════════════════╗\n";
    std::cout << "║ MENU                                       ║\n";
    std::cout << "╠════════════════════════════════════════════╣\n";
    std::cout << "║ 1. Add single video download               ║\n";
    std::cout << "║ 2. Add playlist download                   ║\n";
    std::cout << "║ 3. Configure settings                      ║\n";
    std::cout << "║ 4. Start downloads                         ║\n";
    std::cout << "║ 5. View download progress                  ║\n";
    std::cout << "║ 6. View download history                   ║\n";
    std::cout << "║ 7. Cancel all downloads                    ║\n";
    std::cout << "║ 8. Exit                                    ║\n";
    std::cout << "╚════════════════════════════════════════════╝\n";
    std::cout << "Enter choice: ";
}

bool YouTubeDownloader::checkYtdlpInstallation() {
    std::string command = config.getYtdlpPath() + " --version > /dev/null 2>&1";
    
#ifdef _WIN32
    command = config.getYtdlpPath() + " --version > nul 2>&1";
#endif
    
    int result = system(command.c_str());
    return result == 0;
}

bool YouTubeDownloader::initialize() {
    displayWelcome();
    
    // Initialize logger
    Logger::getInstance().initialize("downloader.log");
    Logger::getInstance().setLogLevel(LogLevel::INFO);
    
    std::cout << "Checking for yt-dlp installation..." << std::endl;
    
    if(!checkYtdlpInstallation()) {
        std::cout << "\n⚠ ERROR: yt-dlp is not installed or not in PATH!\n";
        std::cout << "\nPlease install yt-dlp:\n";
        std::cout << "  - Windows: pip install yt-dlp\n";
        std::cout << "  - Linux/Mac: pip3 install yt-dlp\n";
        std::cout << "  - Or download from: https://github.com/yt-dlp/yt-dlp\n\n";
        return false;
    }
    
    std::cout << "✓ yt-dlp found!\n";
    
    // Initialize thread pool
    threadPool = std::make_unique<ThreadPool>(config.getMaxConcurrentDownloads());
    
    // Initialize playlist parser
    playlistParser = std::make_unique<PlaylistParser>(config.getYtdlpPath());
    
    // Validate configuration
    if(!config.validateConfig()) {
        std::cout << "⚠ Configuration validation failed!\n";
        return false;
    }
    
    Logger::getInstance().info("YouTubeDownloader initialized successfully");
    return true;
}

void YouTubeDownloader::configure() {
    std::cout << "\n╔════════════════════════════════════════════╗\n";
    std::cout << "║ CONFIGURATION                              ║\n";
    std::cout << "╚════════════════════════════════════════════╝\n";
    
    // Download path
    std::cout << "\nCurrent download path: " << config.getDownloadPath() << "\n";
    std::cout << "Enter new path (or press Enter to keep): ";
    std::string path;
    std::getline(std::cin, path);
    if(!path.empty()) {
        config.setDownloadPath(path);
    }
    
    // Format
    std::cout << "\nSelect format:\n";
    std::cout << "1. MP4 (Video)\n";
    std::cout << "2. MP3 (Audio only)\n";
    std::cout << "Choice: ";
    int formatChoice;
    std::cin >> formatChoice;
    std::cin.ignore();
    
    if(formatChoice == 2) {
        config.setFormat(DownloadFormat::MP3);
    } else {
        config.setFormat(DownloadFormat::MP4);
        
        // Quality (only for video)
        std::cout << "\nSelect video quality:\n";
        std::cout << "1. Best available\n";
        std::cout << "2. 1080p\n";
        std::cout << "3. 720p\n";
        std::cout << "4. 480p\n";
        std::cout << "5. 360p\n";
        std::cout << "Choice: ";
        int qualityChoice;
        std::cin >> qualityChoice;
        std::cin.ignore();
        
        switch(qualityChoice) {
            case 2: config.setQuality(VideoQuality::Q_1080P); break;
            case 3: config.setQuality(VideoQuality::Q_720P); break;
            case 4: config.setQuality(VideoQuality::Q_480P); break;
            case 5: config.setQuality(VideoQuality::Q_360P); break;
            default: config.setQuality(VideoQuality::BEST); break;
        }
    }
    
    // Max concurrent downloads
    std::cout << "\nCurrent max concurrent downloads: " 
              << config.getMaxConcurrentDownloads() << "\n";
    std::cout << "Enter new value (1-10, or press Enter to keep): ";
    std::string maxStr;
    std::getline(std::cin, maxStr);
    if(!maxStr.empty()) {
        int max = std::stoi(maxStr);
        config.setMaxConcurrentDownloads(max);
        
        // Recreate thread pool with new size
        threadPool.reset();
        threadPool = std::make_unique<ThreadPool>(config.getMaxConcurrentDownloads());
    }
    
    std::cout << "\n✓ Configuration updated!\n";
}

void YouTubeDownloader::addDownload(const std::string& url) {
    auto task = std::make_shared<DownloadTask>(
        url,
        config.getDownloadPath(),
        config.getFormat(),
        config.getQuality()
    );
    
    std::lock_guard<std::mutex> lock(tasksMutex);
    tasks.push_back(task);
    
    Logger::getInstance().info("Added download task: " + url);
    std::cout << "✓ Download added to queue!\n";
}

void YouTubeDownloader::addPlaylistDownload(const std::string& playlistUrl) {
    std::cout << "Fetching playlist information...\n";
    
    auto videos = playlistParser->getPlaylistVideos(playlistUrl);
    
    if(videos.empty()) {
        std::cout << "⚠ No videos found in playlist!\n";
        return;
    }
    
    std::cout << "Found " << videos.size() << " videos in playlist\n";
    std::cout << "Add all videos? (y/n): ";
    char choice;
    std::cin >> choice;
    std::cin.ignore();
    
    if(choice == 'y' || choice == 'Y') {
        for(const auto& video : videos) {
            addDownload(video.url);
        }
        std::cout << "✓ Added " << videos.size() << " videos to queue!\n";
    }
}

void YouTubeDownloader::startDownloads() {
    std::lock_guard<std::mutex> lock(tasksMutex);
    
    if(tasks.empty()) {
        std::cout << "⚠ No downloads in queue!\n";
        return;
    }
    
    std::cout << "Starting " << tasks.size() << " downloads...\n\n";
    
    for(auto& task : tasks) {
        if(task->getStatus() == TaskStatus::PENDING) {
            auto future = threadPool->enqueue([task, this]() {
                return task->execute(config.getYtdlpPath());
            });
            
            futures[task] = std::move(future);
        }
    }
    
    Logger::getInstance().info("Started download batch");
}

void YouTubeDownloader::cancelDownload(size_t index) {
    std::lock_guard<std::mutex> lock(tasksMutex);
    
    if(index < tasks.size()) {
        tasks[index]->cancel();
        Logger::getInstance().info("Cancelled download at index " + std::to_string(index));
    }
}

void YouTubeDownloader::cancelAllDownloads() {
    std::lock_guard<std::mutex> lock(tasksMutex);
    
    for(auto& task : tasks) {
        task->cancel();
    }
    
    Logger::getInstance().info("Cancelled all downloads");
}

void YouTubeDownloader::displayProgress() {
    std::lock_guard<std::mutex> lock(tasksMutex);
    
    std::cout << "\n╔════════════════════════════════════════════╗\n";
    std::cout << "║ DOWNLOAD PROGRESS                          ║\n";
    std::cout << "╚════════════════════════════════════════════╝\n\n";
    
    if(tasks.empty()) {
        std::cout << "No downloads in queue.\n";
        return;
    }
    
    int completed = 0, downloading = 0, failed = 0, pending = 0;
    
    for(size_t i = 0; i < tasks.size(); ++i) {
        std::cout << "[" << (i + 1) << "] ";
        tasks[i]->printProgress();
        
        switch(tasks[i]->getStatus()) {
            case TaskStatus::COMPLETED: completed++; break;
            case TaskStatus::DOWNLOADING: downloading++; break;
            case TaskStatus::FAILED: failed++; break;
            case TaskStatus::PENDING: pending++; break;
            default: break;
        }
    }
    
    std::cout << "\n" << std::string(48, '-') << "\n";
    std::cout << "Total: " << tasks.size() 
              << " | Completed: " << completed 
              << " | Downloading: " << downloading
              << " | Pending: " << pending 
              << " | Failed: " << failed << "\n";
}

void YouTubeDownloader::displayHistory() {
    std::lock_guard<std::mutex> lock(tasksMutex);
    
    std::cout << "\n╔════════════════════════════════════════════╗\n";
    std::cout << "║ DOWNLOAD HISTORY                           ║\n";
    std::cout << "╚════════════════════════════════════════════╝\n\n";
    
    for(size_t i = 0; i < tasks.size(); ++i) {
        if(tasks[i]->getStatus() == TaskStatus::COMPLETED) {
            std::cout << "[" << (i + 1) << "] " 
                      << tasks[i]->getTitle() << " - " 
                      << tasks[i]->getElapsedTime() << "\n";
        }
    }
}

void YouTubeDownloader::waitForCompletion() {
    threadPool->waitForCompletion();
}

void YouTubeDownloader::run() {
    if(!initialize()) {
        return;
    }
    
    while(true) {
        displayMenu();
        
        int choice;
        std::cin >> choice;
        std::cin.ignore(); // Clear newline
        
        switch(choice) {
            case 1: {
                std::cout << "Enter YouTube URL: ";
                std::string url;
                std::getline(std::cin, url);
                addDownload(url);
                break;
            }
            case 2: {
                std::cout << "Enter Playlist URL: ";
                std::string url;
                std::getline(std::cin, url);
                addPlaylistDownload(url);
                break;
            }
            case 3:
                configure();
                break;
            case 4:
                startDownloads();
                break;
            case 5:
                displayProgress();
                break;
            case 6:
                displayHistory();
                break;
            case 7:
                cancelAllDownloads();
                std::cout << "✓ All downloads cancelled!\n";
                break;
            case 8:
                std::cout << "Exiting...\n";
                cancelAllDownloads();
                waitForCompletion();
                return;
            default:
                std::cout << "Invalid choice!\n";
        }
    }
}