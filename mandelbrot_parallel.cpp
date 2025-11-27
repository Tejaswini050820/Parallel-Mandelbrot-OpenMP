#include <iostream>
#include <fstream>
#include <complex>
#include <vector>
#include <chrono>
#include <omp.h>
using namespace std;

int main() {
    const int width = 1200;
    const int height = 800;
    const int max_iter = 500;

    vector<int> image(width * height);
    vector<int> thread_map(width * height);

    auto start_time = chrono::high_resolution_clock::now();

    int num_threads = 0;

#pragma omp parallel
    {
#pragma omp single
        num_threads = omp_get_num_threads();
    }

#pragma omp parallel for schedule(dynamic)
    for (int y = 0; y < height; y++) {
        int tid = omp_get_thread_num();

        for (int x = 0; x < width; x++) {
            complex<double> c((x - width/2.0) * 4.0/width,
                              (y - height/2.0) * 4.0/width);

            complex<double> z(0,0);
            int iter = 0;

            while (abs(z) < 2.0 && iter < max_iter) {
                z = z*z + c;
                iter++;
            }

            image[y * width + x] = iter;
            thread_map[y * width + x] = tid;
        }
    }

    auto end_time = chrono::high_resolution_clock::now();
    double elapsed = chrono::duration<double>(end_time - start_time).count();

    // ----------------------------------------------------
    // SAVE MAIN FRACTAL (mandelbrot.ppm)
    // ----------------------------------------------------
    {
        ofstream out("mandelbrot.ppm");
        out << "P3\n" << width << " " << height << "\n255\n";

        for (int i = 0; i < width * height; i++) {
            int iter = image[i];
            int color = (iter == max_iter) ? 0 : (iter * 10) % 255;
            out << color << " " << 0 << " " << (255 - color) << "\n";
        }

        out.close();
    }

    // ----------------------------------------------------
    // SAVE THREAD MAP (threadmap.ppm)
    // ----------------------------------------------------
    {
        ofstream out("threadmap.ppm");
        out << "P3\n" << width << " " << height << "\n255\n";

        // fixed 8 colors for threads 0–7
        int colors[8][3] = {
            {255,0,0}, {0,0,255}, {255,255,0}, {0,255,255},
            {255,0,255}, {0,255,0}, {255,128,0}, {128,0,128}
        };

        for (int i = 0; i < width * height; i++) {
            int tid = thread_map[i] % 8;
            out << colors[tid][0] << " "
                << colors[tid][1] << " "
                << colors[tid][2] << "\n";
        }

        out.close();
    }

    // ----------------------------------------------------
    // WRITE VALUES TO A TEXT FILE FOR HTML TO READ
    // ----------------------------------------------------
    {
        ofstream info("stats.txt");
        info << elapsed << "\n" << num_threads << "\n";
        info.close();
    }

    return 0;
}
