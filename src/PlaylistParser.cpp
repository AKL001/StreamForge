#include "../include/PlaylistParser.h"
#include <cstdlib>
#include <fstream>

PlaylistParser::PlaylistParser(const std::string& path) : ytdlpPath(path) {}

std::vector<PlaylistVideo> PlaylistParser::getPlaylistVideos(const std::string& playlistUrl) {
    std::vector<PlaylistVideo> videos;
    std::string tmpFile = "/tmp/playlist_info.txt";

    std::string cmd = ytdlpPath + " --flat-playlist -J \"" + playlistUrl + "\" > " + tmpFile + " 2>/dev/null";
    system(cmd.c_str());

    std::ifstream in(tmpFile);
    if(!in.is_open()) return videos;

    std::string line;
    while(std::getline(in, line)) {
        if(line.find("\"url\"") != std::string::npos) {
            size_t pos = line.find(":");
            std::string id = line.substr(pos + 2);
            id.erase(remove(id.begin(), id.end(), '\"'), id.end());
            id.erase(remove(id.begin(), id.end(), ','), id.end());
            videos.push_back({id, "https://www.youtube.com/watch?v=" + id});
        }
    }
    return videos;
}
