#pragma once
#include <string>
#include <algorithm> 
#include <vector>

struct PlaylistVideo {
    std::string title;
    std::string url;
};

class PlaylistParser {
private:
    std::string ytdlpPath;

public:
    explicit PlaylistParser(const std::string& ytdlpPath);
    std::vector<PlaylistVideo> getPlaylistVideos(const std::string& playlistUrl);
};
