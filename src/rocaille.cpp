// g++ -O3 -o build/cpp/rocaille src/rocaille.cpp -lm
// build/cpp/rocaille output/rocaille
// ffmpeg -framerate 60 -i output/rocaille/output-%03d.ppm -c:v libx264 -pix_fmt yuv420p render/videos/rocaille.mp4
// ffmpeg -i render/videos/rocaille.mp4 -vf "scale=1024:1024" render/gifs/rocaille.gif

// Time taken: 32.393578 seconds
// Time taken: 32393 milliseconds

#include <stdio.h>
#include <errno.h>
#include <math.h>
#include <thread>
#include <vector>
#include <atomic>
#include <chrono>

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
    const char *output_folder_name = "output/rocaille";

    if (argc == 2) {
        output_folder_name = argv[1];
    } else if (argc > 2) {
        printf("Incorrect number of arguments.\n");
        return 1;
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
    std::atomic<int> current_frame{0};

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < num_threads; i += 1) {
        threads.emplace_back([&]() {
            while (true) {
                int frame = current_frame.fetch_add(1);
                if (frame >= max_frame) {
                    break;
                }
                int error = rocaille(output_folder_name, frame);
                if (error != 0) {
                    printf("Error generating frame %d.\n", frame);
                }
            }
        });
    }

    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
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
