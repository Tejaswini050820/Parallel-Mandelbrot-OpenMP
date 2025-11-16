

-----

# 🚀 Parallel Fractal Image Generator (Mandelbrot Set)

This project demonstrates the power of parallel computing by using **OpenMP** to rapidly generate a high-resolution image of the Mandelbrot set. The highly independent nature of the fractal calculation makes it an ideal candidate for parallel acceleration.

-----

## 🔬 Mathematical and Parallel Concept

### Mandelbrot Formula

The Mandelbrot set is defined by the iteration of the complex function:
$$z_{n+1} = z_n^2 + c$$
where $z$ and $c$ are complex numbers. A point $c$ is considered part of the set if the magnitude of $z_n$ remains bounded (typically $\vert z_n \vert \le 2$) after a large number of iterations.

### Parallel Strategy

The calculation for each pixel in the final image is **completely independent** (**Embarrassingly Parallel**).

  * **Implementation:** We used **OpenMP** (Open Multi-Processing) in C++ to instruct the compiler to divide the image rendering loop (the outer loop over the image rows) across **multiple CPU threads**.
  * **Directive:** The `#pragma omp parallel for` directive effectively distributes the workload, achieving significant speedup over sequential execution.

-----

## 📈 Demonstration of Parallel Speedup

The project was compiled using the Microsoft Visual C++ compiler (`cl.exe`) with the `/openmp` flag. The following data compares the performance of the program running on a single CPU thread ($T_1$) versus running on 4 CPU threads ($T_N$).

| Metric | Sequential Run ($T_1$) | Parallel Run ($T_N$) |
| :--- | :--- | :--- |
| **Threads Used ($N$)** | **1** | **4** |
| **Time Taken** | **1.65313 seconds** | **0.385173 seconds** |

### Speedup Calculation

The achieved speedup ($S$) demonstrates the efficiency of the parallel implementation:
$$S = \frac{T_1}{T_N} = \frac{1.65313 \text{ s}}{0.385173 \text{ s}} \approx \mathbf{4.29}$$

The program achieved a **4.29x speedup**, confirming the successful implementation of parallel load distribution and excellent efficiency.

-----

## 🖼️ Final Output

The execution generates a high-resolution Portable Pixmap (`.ppm`) image of the Mandelbrot set.

-----

## ⚙️ Build and Run Instructions

### Prerequisites

  * Microsoft Visual Studio Build Tools (or Community Edition) installed.
  * VS Code launched from the **Developer Command Prompt** environment.

### Compilation (MSVC)

The project is compiled using the following command (defined in the `tasks.json` file):

```bash
cl.exe /openmp /EHsc /O2 /Fe: mandelbrot.exe mandelbrot_parallel.cpp
```

### Execution (Windows)

To reproduce the performance results, run the executable in the **Developer Command Prompt** as follows:

1.  **Run Sequential (1 Thread):**

    ```bash
    set OMP_NUM_THREADS=1
    .\mandelbrot.exe
    ```

2.  **Run Parallel (Max Threads):**

    ```bash
    set OMP_NUM_THREADS=
    .\mandelbrot.exe
    ```

