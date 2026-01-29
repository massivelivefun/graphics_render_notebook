#ifndef HELPER_H
#define HELPER_H

#include <errno.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
#endif

inline int make_dir(const char * path) {
#ifdef _WIN32
    int result = _mkdir(path);
#else
    int result = mkdir(path, 0777);
#endif
    if (result == 0) {
        printf("Folder '%s' created successfully.\n", path);
        return 0;
    }
    if (errno == EEXIST) {
        printf("Folder '%s' already exists.\n", path);
        return 0;
    }
    printf("Error creating folder '%s'.\n", path);
    return 1;
}

inline double get_time() {
#ifdef _WIN32
    LARGE_INTEGER frequency, counter;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / frequency.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
#endif
}

#endif
