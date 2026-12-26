#include "app.h"
#include "../wallpaper_setter/wallpaper_setter.h"

#include <chrono>
#include <iostream>
#include <thread>

void App::run() {
    using namespace std::chrono_literals;

    WallpaperSetter setter;

    std::cout << "init the app" << std::endl;
    setter.searchWallpapers();

    const auto& wallpapers = setter.getWallpapers();
    if (wallpapers.empty()) {
        std::cerr << "No se encontraron fondos\n";
        return;
    }

    for (std::size_t i = 0;; i = (i + 1) % wallpapers.size()) {
        setter.setWallpaper(wallpapers[i]);
        std::this_thread::sleep_for(5min);
    }
}