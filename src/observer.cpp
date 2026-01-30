// g++ -O3 -o build/cpp/observer src/observer.cpp -lm
// build/cpp/observer output/observer
// ffmpeg -framerate 60 -i output/observer/output-%03d.ppm -c:v libx264 -pix_fmt yuv420p render/videos/observer.mp4
// ffmpeg -i render/videos/observer.mp4 -vf "scale=1024:1024" render/gifs/observer.gif

// Time taken: 37.827453 seconds
// Time taken: 37827 milliseconds

#include <stdio.h>
#include <errno.h>
#include <math.h>
#include <thread>
#include <vector>
#include <atomic>
#include <chrono>

#include <cstdint>
#include <vector>

#ifdef _WIN32
    #include <direct.h>
#else
    #include <sys/stat.h>
    #include <sys/types.h>
#endif

#include "cpp_funcs.h"
#include "helper.h"
#include "vec2.h"
#include "vec4.h"

int main(int argc, char ** argv) {
    if (argc > 2) {
        printf("Incorrect number of arguments.\n");
        return 1;
    }

    const char * output_folder_name = "output/observer";

    if (argc == 2) {
        output_folder_name = argv[1];
    }

    if (make_dir(output_folder_name) != 0) {
        return 1;
    }

    const int max_frame = 240;
    int num_threads = std::thread::hardware_concurrency();
    if (num_threads == 0) {
        num_threads = 1;
    }
    std::vector<std::thread> threads;

    uint32_t width = 1024;
    uint32_t height = 1024;

    std::vector<uint8_t> vec_a(width * height, 0);
    std::vector<uint8_t> vec_b(width * height, 0);

    std::vector<uint8_t> * curr = &vec_a;
    std::vector<uint8_t> * prev = &vec_b;

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < max_frame; i += 1) {
        int rows_per_thread = height / num_threads;

        for (int t = 0; t < num_threads; t += 1) {
            int current_frame = i;
            int y_start = t * rows_per_thread;
            int y_end = (t == num_threads - 1) ? height : (t + 1) * rows_per_thread;

            threads.emplace_back([=]() {
                while (true) {
                    int error = observer(current_frame, y_start, y_end, width, height, curr, prev);
                    if (error != 0) {
                        printf("Error generating frame %d.\n", current_frame);
                    }
                    break;
                }
            });
        }

        for (auto& t : threads) {
            if (t.joinable()) {
                t.join();
            }
        }

        threads.clear();

        char filename[PATH_MAX];
        snprintf(filename, sizeof(filename), "%s/output-%03d.ppm", output_folder_name, i);
        FILE * f = fopen(filename, "wb");
        if (f == NULL) {
            printf("File not found: %s\n", filename);
            return 1;
        }
        fprintf(f, "P6\n%d %d\n255\n", width, height);
        fwrite(curr->data(), 1, width * height * 3, f);
        fclose(f);
        printf("Generated %3dx%3d image to %s\n", width, height, filename);

        std::vector<uint8_t> * temp = prev;
        prev = curr;
        curr = temp;
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    printf("Time taken: %f seconds\n", elapsed.count());

    std::chrono::milliseconds ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(elapsed);
    printf("Time taken: %lld milliseconds\n", ms.count());
    
    printf("All frames generated successfully.\n");
    return 0;
}
