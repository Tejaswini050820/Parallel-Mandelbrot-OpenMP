
-----

# 🚀 Parallel Fractal Generator (Mandelbrot) with Thread Visualization

This project demonstrates superior performance by using **OpenMP** to parallelize the generation of the Mandelbrot Set. Our unique contribution is the **Thread Execution Map**, which visually proves the successful distribution of work across multiple CPU cores.

-----

## 🔬 Technical Contribution: Visual Proof of Parallelism

The standard parallel Mandelbrot generator only measures speed. This project goes further:

  * **Decomposition:** The `#pragma omp parallel for` directive splits the image rows among available threads.
  * **Thread Mapping:** The C++ code uses `omp_get_thread_num()` to record the ID of the thread responsible for calculating each pixel.
  * **Visualization:** This thread ID is mapped to a distinct color (Red=Thread 0, Green=Thread 1, etc.) to create the **Thread Map** image. The visible colored stripes confirm that the work was successfully divided and executed concurrently.

-----

## 🛠️ Prerequisites

To successfully execute this project pipeline:

1.  **C++ Compiler:** **MSVC** (Microsoft Visual C++) is used with the `/openmp` flag.
2.  **Visual Studio Code (VS Code):** Used for code editing.
3.  **ImageMagick (v7+):** Installed and in your system's PATH. Used for converting the raw `.ppm` output into web-friendly `.png` images.

-----

## 📁 Project Structure

All execution is managed from the `.vscode` subdirectory:

  * **`PC project/` (Root Directory)**: Contains `mandelbrot.exe`, `index.html`, and the image outputs (`fractal.png`, `threadmap.png`).
  * **`PC project/.vscode/`**: Contains the execution script and configurations.

-----

## 🚀 Execution Instructions (The Full Pipeline)

Execute the full pipeline, which generates both the fractal and the thread map, converts the images, and launches the web application.

### 1\. Navigate to the Script Folder

Open **Windows PowerShell** and navigate to the directory containing the execution script:

```bash
cd "C:\Users\Tejaswini S\OneDrive\PC project\.vscode"
```

### 2\. Run the Pipeline Script

Execute the script using the Command Interpreter:

```bash
cmd /c run_app.cmd
```

### 3\. Key Demonstration Points

  * **Pause 1 (C++ Execution):** When the Command Prompt pauses, note the low **Execution Time** (proving the speedup). Press **Enter** to proceed.
  * **Final Output:** The browser will open, displaying both the **Mandelbrot Image** and the **Thread Execution Map** (the visual proof).

-----