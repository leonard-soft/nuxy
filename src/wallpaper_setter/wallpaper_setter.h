#pragma once

#include <filesystem>
#include <string>
#include <vector>

class WallpaperSetter {
public:
    void searchWallpapers();
    bool setWallpaper(const std::string& imagePath);
    const std::vector<std::string>& getWallpapers() const { return images; }

    static std::filesystem::path getWallpapersDirectory();

private:
    std::vector<std::string> images;
};
