#ifndef CPP_FUNCS_H
#define CPP_FUNCS_H

#include <cmath>

#include "vec2.h"
#include "vec4.h"

inline float fract_floats(float x) {
    return x - floorf(x);
}

static inline int split(const char * const output_folder_name, int frame) {
    char buf[PATH_MAX];
    snprintf(buf, sizeof(buf), "%s/output-%03d.ppm", output_folder_name, frame);
    FILE *f = fopen(buf, "wb");
    if (f == NULL) {
        return 1;
    }
    int w = 1024;
    int h = 1024;
    fprintf(f, "P6\n");
    fprintf(f, "%d %d\n", w, h);
    fprintf(f, "255\n");
    vec2 r = { (float) w, (float) h };
    float t = ((float) frame / 240) * 2 * M_PI;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            vec2 FC = { (float) x, (float) (h - 1 - y) };
            vec4 o;
            vec2 p = (2.0 * FC.xy() - r) / r.y;
            vec2 c = 4.0 * p / (3.0 - p.y) + t;
            p = 5.0 * p / (2.0 + fract_floats(dot(cos(round(c) + r), sin(ceil(c + cos(c / 0.1))))) - p.y) + t;
            o = tanh(0.2 / abs(sin(p.x + p.y + vec4(1.0, 0.7, 0.6, 0.0) * sin(p.y))));
            o *= o;
            o = 1.0 - o;
            // if(o.x > 1.0f) o.x = 1.0f;
            // if(o.y > 1.0f) o.y = 1.0f;
            // if(o.z > 1.0f) o.z = 1.0f;
            fputc((o.x * 255), f);
            fputc((o.y * 255), f);
            fputc((o.z * 255), f);
        }
    }
    fclose(f);
    printf("Generated %3dx%3d image to %s\n", w, h, buf);
    return 0;
}

static inline int nova(const char * const output_folder_name, int frame) {
    char buf[PATH_MAX];
    snprintf(buf, sizeof(buf), "%s/output-%03d.ppm", output_folder_name, frame);
    FILE *f = fopen(buf, "wb");
    if (f == NULL) {
        return 1;
    }
    int w = 1024;
    int h = 1024;
    fprintf(f, "P6\n");
    fprintf(f, "%d %d\n", w, h);
    fprintf(f, "255\n");
    vec2 r = { (float) w, (float) h };
    float t = ((float) frame / 240) * 2 * M_PI;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            vec2 FC = { (float) x, (float) y };
            vec4 o;
            vec2 p = (FC.xy() * 2.0 - r.x) / r.y;
            float l = 1.0 - length(p);
            o += tanh((1.1 + sin(p.x + t + vec4(0,2,4,0))) / 2e2 / fmax(l, -l * 0.1));
            fputc((o.x * 255), f);
            fputc((o.y * 255), f);
            fputc((o.z * 255), f);
        }
    }
    fclose(f);
    printf("Generated %3dx%3d image to %s\n", w, h, buf);
    return 0;
}

static inline int plasma(const char * const output_folder_name, int frame) {
    char buf[PATH_MAX];
    snprintf(buf, sizeof(buf), "%s/output-%03d.ppm", output_folder_name, frame);
    FILE *f = fopen(buf, "wb");
    if (f == NULL) {
        return 1;
    }
    int w = 1024;
    int h = 1024;
    fprintf(f, "P6\n");
    fprintf(f, "%d %d\n", w, h);
    fprintf(f, "255\n");
    vec2 r = { (float) w, (float) h };
    float t = ((float) frame / 240) * 2 * M_PI;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            vec4 o;
            vec2 FC = { (float) x, (float) y };
            vec2 p = (FC * 2.0 - r) / r.y;
            vec2 l;
            vec2 i;
            vec2 v = p * (l += 4.0 - 4.0 * abs(0.7 - dot(p, p)));
            for (; i.y++ < 8.0; o += (sin(v.xyyx()) + 1.0) * abs(v.x - v.y)) {
                v += cos(v.yx() * i.y + i + t) / i.y + 0.7;
            }
            o = tanh(5.0 * exp(l.x - 4.0 - p.y * vec4(-1,1,2,0)) / o);
            fputc((o.x * 255), f);
            fputc((o.y * 255), f);
            fputc((o.z * 255), f);
        }
    }
    fclose(f);
    printf("Generated %3dx%3d image to %s\n", w, h, buf);
    return 0;
}

static inline int rocaille(const char * const output_folder_name, int frame) {
    char buf[PATH_MAX];
    snprintf(buf, sizeof(buf), "%s/output-%03d.ppm", output_folder_name, frame);
    FILE *f = fopen(buf, "wb");
    if (f == NULL) {
        return 1;
    }
    int w = 1024;
    int h = 1024;
    fprintf(f, "P6\n");
    fprintf(f, "%d %d\n", w, h);
    fprintf(f, "255\n");
    vec2 r = { (float) w, (float) h };
    float t = ((float) frame / 240) * 2 * M_PI;
    for (int y = 0; y < h; y += 1) {
        for (int x = 0; x < w; x += 1) {
            vec4 o;
            vec2 FC = { (float) x, (float) y };
            vec2 p = (FC.xy() * 2.0 - r) / r.y / 0.3;
            vec2 v;
            for (float i = 0.0, f = 0.0; (i += 1.0) < 1e1; o += (cos(i + vec4(0, 1, 2, 3)) + 1.0) / 6.0 / length(v)) {
                for (v = p, f = 0.0; (f += 1.0) < 9.0; v += sin(v.yx() * f + i + r + t) / f);
            }
            o = tanh(o * o);
            fputc((o.x * 255), f);
            fputc((o.y * 255), f);
            fputc((o.z * 255), f);
        }
    }
    fclose(f);
    printf("Generated %3dx%3d image to %s\n", w, h, buf);
    return 0;
}

#endif
