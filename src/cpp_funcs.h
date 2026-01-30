#ifndef CPP_FUNCS_H
#define CPP_FUNCS_H

#include <cmath>

#include "vec2.h"
#include "vec4.h"

inline float fract_floats(float x) {
    return x - floorf(x);
}

static inline int observer(int frame, int start_y, int end_y, int width, int height, std::vector<uint8_t> * curr, std::vector<uint8_t> * prev) {
    vec2 r = { (float) width, (float) height };
    float t = ((float) frame / 240) * 2.0 * M_PI;
    for (int y = start_y; y < end_y; y += 1) {
        for (int x = 0; x < width; x += 1) {
            int idx = (y * width + x) * 3;
            vec2 FC = { (float) (width - 1 - x), (float) (height - 1 - y) };
            vec4 o;
            vec2 p = (FC.xy() * 2.0 - r) / r.y / 0.2;
            vec2 v;
            for (float i = 0.0, l = length(v) - i, f = 0.0; (i += 1) < 1e1; o += 0.03 / fmax(l, -l * 3.0) * (cos(t - i * 0.4 + 0.1 / l + vec4(0.0, 1.0, 2.0, 3.0)) + 1.1)) {
                for (v = p, f = 0.0; (f += 1) < 9.0; v += sin(ceil(v * f + i * 0.9) - t / 2.0) / f);
                l = length(v) - i;
            }
            vec2 location = (FC.xy() + r.y * 0.05f * sin(FC.xy() + FC.yx() / 0.6f)) / r;
            int lx = (int)(location.x * width);
            int ly = (int)(location.y * height);

            if (lx < 0) {
                lx = 0;
            }
            if (lx >= width) {
                lx = width - 1;
            }
            if (ly < 0) {
                ly = 0;
            }
            if (ly >= height) {
                ly = height - 1;
            }

            int lookup_idx = (ly * width + lx) * 3;
            uint8_t * prev_data_ptr = prev->data();
            
            vec4 prev_color = {
                prev_data_ptr[lookup_idx + 0] / 255.0f,
                prev_data_ptr[lookup_idx + 1] / 255.0f,
                prev_data_ptr[lookup_idx + 2] / 255.0f,
                0.0f
            };

            o = max(tanh(o + prev_color * o), 0.0f);
            
            uint8_t * curr_data_ptr = curr->data();
            curr_data_ptr[idx + 0] = (uint8_t)(fminf(o.x, 1.0f) * 255.0f);
            curr_data_ptr[idx + 1] = (uint8_t)(fminf(o.y, 1.0f) * 255.0f);
            curr_data_ptr[idx + 2] = (uint8_t)(fminf(o.z, 1.0f) * 255.0f);
        }
    }
    return 0;
}

static inline int mosaic(const char * const output_folder_name, int frame) {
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
            vec2 FC = { (float) (w - 1 - x), (float) (h - 1 - y) };
            vec4 o;
            vec2 p = 3.0 * (FC.xy() * 2.0 - r) / r.y;
            vec2 v = p + p + (t + r) * cos(r + ceil(p + sin(p * 5.0))).yx();
            o = tanh(0.1 * (cos(0.6 * p.x + 0.3 * sin(v.y) + vec4(0.0, 1.0, 2.0, 3.0)) + 1.0) / length(0.9 + sin(v)));
            fputc((o.x * 255), f);
            fputc((o.y * 255), f);
            fputc((o.z * 255), f);
        }
    }
    fclose(f);
    printf("Generated %3dx%3d image to %s\n", w, h, buf);
    return 0;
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
