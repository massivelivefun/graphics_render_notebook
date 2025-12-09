#include <stdio.h>
#include <errno.h>

#ifdef _WIN32
    #include <direct.h>
#else
    #include <sys/stat.h>
    #include <sys/types.h>
#endif

int main(int argc, char *argv[]) {
    char buf[256];
    const char *outputFolderName = "output";
    int result;

    if (argc == 2) {
        outputFolderName = argv[1];
    } else {
        printf("Incorrect number of arguments.\n");
        return 1;
    }

    #ifdef _WIN32
        result = _mkdir(outputFolderName);
    #else
        result = mkdir(outputFolderName, 0777);
    #endif

    if (result == 0) {
        printf("Folder '%s' created successfully.\n", outputFolderName);
    } else {
        if (errno == EEXIST) {
            printf("Folder '%s' already exists.\n", outputFolderName);
        } else {
            printf("Error creating folder '%s'.\n", outputFolderName);
            return 1;
        }
    }

    for (int i = 0; i < 60; i++) {
        snprintf(buf, sizeof(buf), "%s/output-%02d.ppm", outputFolderName, i);
        const char *output_path = buf;
        FILE *f = fopen(output_path, "wb");
        if (f == NULL) {
            printf("Error opening file\n");
            return 1;
        }
        int w = 16*60;
        int h = 9*60;
        fprintf(f, "P6\n");
        fprintf(f, "%d %d\n", w, h);
        fprintf(f, "255\n");
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                if (((y + i)/60 + (x + i)/60) % 2) {
                    fputc(0xFF, f);
                    fputc(0x00, f);
                    fputc(0x00, f);
                } else {
                    fputc(0x00, f);
                    fputc(0x00, f);
                    fputc(0x00, f);
                }
            }
        }
        fclose(f);
        printf("Generated %dx%d image to %s\n", w, h, output_path);
    }
    return 0;
}
