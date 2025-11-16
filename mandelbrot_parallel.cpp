#include <iostream>
#include <fstream>
#include <cmath>
#include <omp.h>

using namespace std;

// Function to calculate Mandelbrot iterations
int calculate_mandelbrot(double c_re, double c_im, int max_iter) {
    double z_re = 0.0;
    double z_im = 0.0;
    int n = 0;

    while (z_re * z_re + z_im * z_im <= 4.0 && n < max_iter) {
        double z_re_temp = z_re * z_re - z_im * z_im + c_re;
        z_im = 2.0 * z_re * z_im + c_im;
        z_re = z_re_temp;
        n++;
    }
    return n;
}

// Convert iteration count → RGB color
void get_color(int iterations, int max_iter, int& r, int& g, int& b) {
    if (iterations == max_iter) {
        r = g = b = 0; // inside set = black
    } else {
        double t = (double)iterations / max_iter;
        r = (int)(9 * (1 - t) * t * t * t * 255);
        g = (int)(15 * (1 - t) * (1 - t) * t * t * 255);
        b = (int)(8.5 * (1 - t) * (1 - t) * (1 - t) * t * 255);
    }
}

int main() {

    const int WIDTH = 1920;
    const int HEIGHT = 1080;
    const int MAX_ITER = 500;

    const double MIN_X = -2.0, MAX_X = 1.0;
    const double MIN_Y = -1.0, MAX_Y = 1.0;

    unsigned char* pixels = new unsigned char[HEIGHT * WIDTH * 3];

    int y, x, iterations, r, g, b, pixel_index;
    double c_re, c_im;

    cout << "Starting Mandelbrot rendering..." << endl;
    double start_time = omp_get_wtime();

    // --- FIXED OPENMP PRAGMA ---
    #pragma omp parallel for default(none) \
        shared(pixels) \
        private(y, x, c_re, c_im, iterations, r, g, b, pixel_index) \
        schedule(dynamic)
    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {

            c_re = MIN_X + (double)x / WIDTH * (MAX_X - MIN_X);
            c_im = MIN_Y + (double)y / HEIGHT * (MAX_Y - MIN_Y);

            iterations = calculate_mandelbrot(c_re, c_im, MAX_ITER);

            get_color(iterations, MAX_ITER, r, g, b);

            pixel_index = (y * WIDTH + x) * 3;
            pixels[pixel_index + 0] = (unsigned char)r;
            pixels[pixel_index + 1] = (unsigned char)g;
            pixels[pixel_index + 2] = (unsigned char)b;
        }
    }

    double end_time = omp_get_wtime();
    cout << "------------------------------------------\n";
    cout << "Rendering complete.\n";
    cout << "Time taken: " << end_time - start_time << " seconds\n";
#ifdef _OPENMP
    cout << "Threads used: " << omp_get_max_threads() << endl;
#else
    cout << "OpenMP not enabled.\n";
#endif
    cout << "------------------------------------------\n";

    // Save PPM image
    ofstream ofs("mandelbrot_parallel.ppm", ios::out | ios::binary);
    if (ofs.is_open()) {
        ofs << "P6\n" << WIDTH << " " << HEIGHT << "\n255\n";
        ofs.write((char*)pixels, HEIGHT * WIDTH * 3);
        ofs.close();
        cout << "Image saved as: mandelbrot_parallel.ppm\n";
    } else {
        cerr << "ERROR: Could not save image.\n";
    }

    delete[] pixels;
    return 0;
}
