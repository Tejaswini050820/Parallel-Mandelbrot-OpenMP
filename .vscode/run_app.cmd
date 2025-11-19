@echo off
pushd ..

REM Run C++ program (we know this works and pauses)
echo Running parallel C++ engine...
mandelbrot.exe
pause 

REM --- CHECK FOR OUTPUT FILE BEFORE CONVERSION ---
if not exist mandelbrot_parallel.ppm (
    echo ERROR: C++ program did not produce mandelbrot_parallel.ppm
    echo Check the C++ code or the permissions for file writing.
    pause
    popd
    exit /b 1
)

REM 3. Convert the PPM output to PNG
echo Converting PPM to PNG using ImageMagick...
magick mandelbrot_parallel.ppm mandelbrot_parallel.png

REM 4. Open the web interface
echo Opening web application...
start index.html

popd

echo "--- Execution Complete ---"
pause