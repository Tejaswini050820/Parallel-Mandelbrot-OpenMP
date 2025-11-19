

## 💻 Parallel Fractal Generator (Mandelbrot)

This project implements a parallelized algorithm (using **OpenMP**) to generate the Mandelbrot set. The workflow automates the entire process: executing the C++ code, measuring performance, converting the image output, and displaying the results in a web browser.

-----

## 🛠️ Prerequisites

To successfully execute this project pipeline, ensure the following software is installed and configured on your system:

1.  **C++ Compiler:** A compiler that supports parallel programming with **OpenMP** (e.g., GCC, MSVC, Clang). The compiled executable (`mandelbrot.exe`) must be present in the project root.
2.  **Visual Studio Code (VS Code):** Used for code editing and environment configuration.
3.  **ImageMagick (v7+):** This tool must be installed and added to your system's **PATH** environment variable. The `run_app.cmd` script requires the **`magick`** command to convert the raw C++ `.ppm` output into a web-friendly `.png` image.

-----

## 🚀 Execution Instructions (The Full Pipeline)

The entire project workflow is managed by the `run_app.cmd` batch script.

### 1\. Navigate to the Script Folder

Open **Windows PowerShell** and navigate to the directory containing the execution script:

```bash
cd "C:\Users\Tejaswini S\OneDrive\PC project\.vscode"
```

### 2\. Run the Pipeline Script

Execute the script using the Command Interpreter (`cmd /c`) to ensure the batch script runs reliably:

```bash
cmd /c run_app.cmd
```

### 3\. Key Interaction Points

The Command Prompt window will guide you through the process, pausing for user input:

| Step | Status in Command Prompt | Required User Action |
| :--- | :--- | :--- |
| **C++ Execution** | Displays `Rendering complete...` and **`Press any key to continue . . .`** (First Pause) | **Press Enter (or any key).** This confirms the successful parallel execution and triggers the image conversion. |
| **Final Display** | The script executes ImageMagick, opens the browser, and then pauses at the end. | **Review the output** in the newly opened web browser, then press **Enter** in the Command Prompt to close it. |

### 📊 Expected Output

The web browser will open `index.html` and display the generated Mandelbrot image, along with the performance metrics, including the total **Execution Time** and the achieved **Speedup** of the parallel engine.

-----

## 📁 Project Structure

The project files are organized to facilitate the automated execution script:

  * **`PC project/` (Root Directory)**
      * `mandelbrot.exe` (The compiled application)
      * `mandelbrot_parallel.cpp` (Source code)
      * `index.html` (Web page for displaying results)
      * `mandelbrot_parallel.ppm` / `.png` (Image outputs)
  * **`PC project/.vscode/`**
      * `run_app.cmd` (The execution script containing all the logic)
      * `tasks.json`, `settings.json` (VS Code configuration files)