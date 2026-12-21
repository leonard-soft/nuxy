# Nuxy

A simple wallpaper manager for Linux, written in C++.

Nuxy automatically cycles through the images in your `~/wallpapers` folder and changes the background every 5 minutes using [`feh`](https://github.com/derf/feh).

## Features

- **Automatic rotation**: changes the wallpaper every 5 minutes.
- **Lightweight**: small C++ implementation with no heavy dependencies.
- **Supported formats**: `.jpg`, `.jpeg` and `.png`.
- **Simple, fixed folder**: reads images from `~/wallpapers`.
- **Sample wallpapers included**: the package ships with a few images in `src/static/`.

## How it works

1. On startup, Nuxy scans the `~/wallpapers` directory.
2. It stores in memory the paths of files with a `.jpg`, `.jpeg` or `.png` extension.
3. It sets the first wallpaper found and keeps rotating in a loop.
4. It waits **5 minutes** between each change.

> Note: the scan is performed only once when the application starts (new images are not detected until you restart it).

## Requirements

- Linux
- `g++` (to compile)
- [`feh`](https://github.com/derf/feh) (to apply the wallpaper)

On Arch Linux-based systems:

```bash
sudo pacman -S gcc feh
```

## Installation

### Option 1: Build manually

From the repository root:

```bash
g++ -O3 -o nuxy src/main.cpp src/app/App.cpp src/wallpaper_setter/WallpaperSetter.cpp
```

Then you can run it with:

```bash
./nuxy
```

If you want to install it system-wide:

```bash
sudo install -Dm755 nuxy /usr/bin/nuxy
```

### Option 2: Use the `PKGBUILD` (Arch Linux)

The repository includes a `PKGBUILD` file for packaging on Arch Linux.

```bash
makepkg -si
```

The package installs the binary at `/usr/bin/nuxy` and copies sample wallpapers to `~/wallpapers`.

## Usage

1. Create the wallpapers folder (if it doesn't exist):

   ```bash
   mkdir -p ~/wallpapers
   ```

2. Place your images (`.jpg`, `.jpeg`, `.png`) inside `~/wallpapers`.

3. Run Nuxy:

   ```bash
   nuxy
   ```

Nuxy will keep running and change the wallpaper every 5 minutes.

### Running it in the background

```bash
nuxy &
```

To stop it:

```bash
pkill nuxy
```

## Project structure

```text
.
├── LICENSE
├── PKGBUILD
└── src/
    ├── main.cpp
    ├── app/
    │   ├── App.cpp
    │   └── app.h
    ├── wallpaper_setter/
    │   ├── WallpaperSetter.cpp
    │   └── wallpaper_setter.h
    └── static/
        ├── 05.jpg
        ├── 10.jpg
        ├── 12.jpg
        ├── 13.jpg
        ├── 15.jpg
        ├── black.jpg
        └── dark-gray.jpg
```

## Notes

- Nuxy only looks for images at the top level of `~/wallpapers` (it does not traverse subfolders).
- The change interval is fixed at 5 minutes (defined in the code).
- The current implementation uses `feh` to set the background, so it works best in environments where `feh` is compatible with the window manager/desktop.
- In `src/wallpaper_setter/WallpaperSetter.cpp` there are hardcoded transition paths (`/home/liux/wallpapers/nuxy/...`), which may need to be adjusted if you want to use that transition on your machine.

## License

This project is licensed under the [MIT](./LICENSE) license.  
Copyright (c) 2024 leonard-soft.
