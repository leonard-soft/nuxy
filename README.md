# Nuxy

Un gestor de fondos de pantalla simple para Linux, escrito en C++.

Nuxy recorre automáticamente las imágenes de tu carpeta `~/wallpapers` y cambia el fondo cada 5 minutos usando [`feh`](https://github.com/derf/feh).

## Características

- **Rotación automática**: cambia el wallpaper cada 5 minutos.
- **Ligero**: implementación pequeña en C++, sin dependencias pesadas.
- **Formatos soportados**: `.jpg`, `.jpeg` y `.png`.
- **Carpeta fija y simple**: lee las imágenes desde `~/wallpapers`.
- **Fondos de ejemplo incluidos**: el paquete incluye algunas imágenes en `src/static/`.

## Cómo funciona

1. Al iniciar, Nuxy escanea el directorio `~/wallpapers`.
2. Guarda en memoria las rutas de los archivos con extensión `.jpg`, `.jpeg` o `.png`.
3. Establece el primer fondo encontrado y continúa rotando en bucle.
4. Entre cada cambio espera **5 minutos**.

> Nota: el escaneo se realiza una sola vez al iniciar la aplicación (no detecta imágenes nuevas hasta reiniciar).

## Requisitos

- Linux
- `g++` (para compilar)
- [`feh`](https://github.com/derf/feh) (para aplicar el fondo de pantalla)

En sistemas basados en Arch Linux:

```bash
sudo pacman -S gcc feh
```

## Instalación

### Opción 1: Compilar manualmente

Desde la raíz del repositorio:

```bash
g++ -O3 -o nuxy src/main.cpp src/app/App.cpp src/wallpaper_setter/WallpaperSetter.cpp
```

Luego puedes ejecutarlo con:

```bash
./nuxy
```

Si quieres instalarlo en el sistema:

```bash
sudo install -Dm755 nuxy /usr/bin/nuxy
```

### Opción 2: Usar el `PKGBUILD` (Arch Linux)

El repositorio incluye un archivo `PKGBUILD` para empaquetado en Arch Linux.

```bash
makepkg -si
```

El paquete instala el binario en `/usr/bin/nuxy` y copia fondos de ejemplo en `~/wallpapers`.

## Uso

1. Crea la carpeta de wallpapers (si no existe):

   ```bash
   mkdir -p ~/wallpapers
   ```

2. Coloca tus imágenes (`.jpg`, `.jpeg`, `.png`) dentro de `~/wallpapers`.

3. Ejecuta Nuxy:

   ```bash
   nuxy
   ```

Nuxy se quedará corriendo y cambiará el fondo cada 5 minutos.

### Ejecutarlo en segundo plano

```bash
nuxy &
```

Para detenerlo:

```bash
pkill nuxy
```

## Estructura del proyecto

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

## Notas

- Nuxy busca imágenes solo en el nivel superior de `~/wallpapers` (no recorre subcarpetas).
- El intervalo de cambio está fijado en 5 minutos (definido en el código).
- La implementación actual usa `feh` para establecer el fondo, por lo que funciona mejor en entornos donde `feh` es compatible con el gestor de ventanas/escritorio.
- En `src/wallpaper_setter/WallpaperSetter.cpp` hay rutas de transición hardcodeadas (`/home/liux/wallpapers/nuxy/...`), lo que puede requerir ajuste si quieres usar esa transición en tu equipo.

## Licencia

Este proyecto está bajo la licencia [MIT](./LICENSE).  
Copyright (c) 2024 leonard-soft.
