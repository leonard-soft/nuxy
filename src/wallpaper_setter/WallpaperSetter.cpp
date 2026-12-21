#include "wallpaper_setter.h"
#include <algorithm>
#include <cstdlib>
#include <sys/wait.h>
#include <unistd.h>

namespace fs = std::filesystem;

namespace {
    bool hasImageExtension(const fs::path& p) {
        std::string ext = p.extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        return ext == ".jpg" || ext == ".jpeg" || ext == ".png";
    }
}

fs::path WallpaperSetter::getWallpapersDirectory() {
    const char* home = std::getenv("HOME");
    if (!home) return {};
    return fs::path(home) / "wallpapers";
}

void WallpaperSetter::searchWallpapers() {
    images.clear();
    const fs::path dir = getWallpapersDirectory();
    std::error_code ec;
    if (dir.empty() || !fs::is_directory(dir, ec)) return;

    for (const auto& entry : fs::directory_iterator(dir, ec)) {
        if (entry.is_regular_file() && hasImageExtension(entry.path()))
            images.push_back(entry.path().string());
    }
}

bool WallpaperSetter::setWallpaper(const std::string& imagePath) {
    pid_t pid = fork();
    if (pid < 0) return false;
    if (pid == 0) {
        execlp("feh", "feh", "--bg-fill", imagePath.c_str(), (char*)nullptr);
        _exit(127);
    }
    int status = 0;
    waitpid(pid, &status, 0);
    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}
