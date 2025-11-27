@echo off
setlocal

echo Working directory: %CD%\..

cd ..

echo Compiling...

cl /openmp /O2 mandelbrot_parallel.cpp /Fe:mandelbrot.exe
if errorlevel 1 (
    echo Compilation failed!
    exit /b
)

echo Running program...
mandelbrot.exe

echo Converting PPM to PNG...

magick mandelbrot.ppm mandelbrot.png
magick threadmap.ppm threadmap.png

echo Done. Opening webpage...
start index.html
