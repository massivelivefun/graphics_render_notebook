// gcc -O3 -o build/c/checkerboard src/checkerboard.c -lm
// build/c/checkerboard output/checkerboard
// ffmpeg -framerate 60 -i output/checkerboard/output-%02d.ppm -c:v libx264 -pix_fmt yuv420p render/videos/checkerboard.mp4
// ffmpeg -i render/videos/checkerboard.mp4 -vf "scale=960:540" render/gifs/checkerboard.gif

// Time taken: 0.066357 seconds
// Time taken: 66.36 milliseconds

#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
    #include <direct.h>
    #include <process.h>
#else
    #include <pthread.h>
    #include <sys/stat.h>
    #include <sys/types.h>
#endif

#include "c_funcs.h"
#include "helper.h"

static char * GLOBAL_OUTPUT_FOLDER = "output/checkerboard";
const static int GLOBAL_TOTAL_FRAMES = 60;
volatile int GLOBAL_FRAME_COUNTER = 0;

#ifdef _WIN32
    unsigned __stdcall render_frames(void * arg)
#else
    void * render_frames(void * arg)
#endif
{
    (void)arg;
    int frame = __atomic_fetch_add(&GLOBAL_FRAME_COUNTER, 1, __ATOMIC_SEQ_CST);
    if (frame >= GLOBAL_TOTAL_FRAMES) {
    #ifdef _WIN32
        return 0;
    #else
        return NULL;
    #endif
    }
    int error = checkerboard(GLOBAL_OUTPUT_FOLDER, frame);
    if (error != 0) {
        printf("Error generating frame %d.\n", frame);
    } 
#ifdef _WIN32
    return 0;
#else
    return NULL;
#endif
}

int get_core_count() {
#ifdef _WIN32
    SYSTEM_INFO sysinfo;
    GetSystemInfo(&sysinfo);
    return sysinfo.dwNumberOfProcessors;
#else
    return sysconf(_SC_NPROCESSORS_ONLN);
#endif
}

int main(int argc, char ** argv) {
    if (argc > 2) {
        printf("Incorrect number of arguments.\n");
        return 1;
    }

    if (argc == 2) {
        GLOBAL_OUTPUT_FOLDER = argv[1];
    }

    if (make_dir(GLOBAL_OUTPUT_FOLDER) != 0) {
        return 1;
    }

    int num_threads = get_core_count();
    if (num_threads < 1) {
        num_threads = 1;
    }
    if (num_threads > GLOBAL_TOTAL_FRAMES) {
        num_threads = GLOBAL_TOTAL_FRAMES;
    }

#ifdef _WIN32
    HANDLE *threads = malloc(sizeof(HANDLE) * num_threads);
#else
    pthread_t *threads = malloc(sizeof(pthread_t) * num_threads);
#endif

    GLOBAL_FRAME_COUNTER = 0;
    double start_time = get_time();

    for (int t = 0; t < num_threads; t += 1) {
    #ifdef _WIN32
        threads[t] = (HANDLE)_beginthreadex(NULL, 0, render_frames, NULL, 0, NULL);
    #else
        pthread_create(&threads[t], NULL, render_frames, NULL);
    #endif
    }

    for (int t = 0; t < num_threads; t += 1) {
    #ifdef _WIN32
        WaitForSingleObject(threads[t], INFINITE);
        CloseHandle(threads[t]);
    #else
        pthread_join(threads[t], NULL);
    #endif
    }

    double end_time = get_time();
    free(threads);

    printf("Time taken: %f seconds\n", end_time - start_time);
    printf("Time taken: %.2f milliseconds\n", (end_time - start_time) * 1000.0);
    printf("All frames generated successfully.\n");
    return 0;
}
