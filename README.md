# 🎬 YouTube Downloader (C++17)

A **multi-threaded YouTube downloader** built around `yt-dlp`, featuring:
- Thread pool concurrency
- Playlist parsing
- Configurable format (MP3 / MP4)
- Logging & progress display

### 🛠️ Build
```bash
mkdir build && cd build
cmake ..
make
```
```bash
./youtube-downloader
$ ./youtube-downloader
✓ yt-dlp found!
MENU:
1. Add single video download
2. Add playlist download
```
B **To clean up**
```bash
make fclean
```