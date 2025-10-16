#include "../include/DownloadTask.h"
#include <cstdlib>
#include <sstream>

DownloadTask::DownloadTask(const std::string& u, const std::string& out, DownloadFormat f, VideoQuality q)
    : url(u), outputPath(out), format(f), quality(q), status(TaskStatus::PENDING) {}

bool DownloadTask::execute(const std::string& ytdlpPath) {
    status = TaskStatus::DOWNLOADING;
    startTime = std::chrono::steady_clock::now();

    std::ostringstream cmd;
    cmd << ytdlpPath << " -o \"" << outputPath << "/%(title)s.%(ext)s\" ";

    if (format == DownloadFormat::MP3)
        cmd << "-x --audio-format mp3 ";
    else {
        switch (quality) {
            case VideoQuality::Q_1080P: cmd << "-f \"bestvideo[height<=1080]+bestaudio/best\" "; break;
            case VideoQuality::Q_720P:  cmd << "-f \"bestvideo[height<=720]+bestaudio/best\" "; break;
            case VideoQuality::Q_480P:  cmd << "-f \"bestvideo[height<=480]+bestaudio/best\" "; break;
            case VideoQuality::Q_360P:  cmd << "-f \"bestvideo[height<=360]+bestaudio/best\" "; break;
            default: break;
        }
    }

    cmd << "\"" << url << "\" > /dev/null 2>&1";
    int ret = system(cmd.str().c_str());

    endTime = std::chrono::steady_clock::now();
    status = (ret == 0) ? TaskStatus::COMPLETED : TaskStatus::FAILED;
    return ret == 0;
}

void DownloadTask::cancel() { status = TaskStatus::CANCELLED; }

void DownloadTask::printProgress() const {
    std::string s;
    switch (status) {
        case TaskStatus::PENDING: s = "Pending"; break;
        case TaskStatus::DOWNLOADING: s = "Downloading"; break;
        case TaskStatus::COMPLETED: s = "Completed"; break;
        case TaskStatus::FAILED: s = "Failed"; break;
        case TaskStatus::CANCELLED: s = "Cancelled"; break;
    }
    std::cout << s << " - " << url << "\n";
}

std::string DownloadTask::getTitle() const {
    size_t pos = url.find_last_of('=');
    return (pos != std::string::npos) ? url.substr(pos + 1) : url;
}

std::string DownloadTask::getElapsedTime() const {
    using namespace std::chrono;
    auto duration = duration_cast<seconds>(endTime - startTime).count();
    std::ostringstream oss;
    oss << duration << "s";
    return oss.str();
}
