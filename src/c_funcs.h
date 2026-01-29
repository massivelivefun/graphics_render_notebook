#ifndef C_FUNCS_H
#define C_FUNCS_H

static inline int checkerboard(const char * outputFolderName, int frame) {
    char buf[PATH_MAX];
    snprintf(buf, sizeof(buf), "%s/output-%03d.ppm", outputFolderName, frame);
    FILE * f = fopen(buf, "wb");
    if (f == NULL) {
        return 1;
    }
    int w = 16 * 60;
    int h = 9 * 60;
    fprintf(f, "P6\n");
    fprintf(f, "%d %d\n", w, h);
    fprintf(f, "255\n");
    for (int y = 0; y < h; y += 1) {
        for (int x = 0; x < w; x += 1) {
            if (((y + frame) / 60 + (x + frame) / 60) % 2) {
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
    printf("Generated %3dx%3d image to %s\n", w, h, buf);
    return 0;
}

#endif
