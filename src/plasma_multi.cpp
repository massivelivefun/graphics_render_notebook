// gcc -O3 -o main main.cpp -lm
// ./main output
// ffmpeg -framerate 60 -i output/output-%03d.ppm -c:v libx264 -pix_fmt yuv420p render/plasma.mp4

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

struct vec4 {
    float x, y, z, w;
    vec4(float x = 0, float y = 0, float z = 0, float w = 0):
        x(x), y(y), z(z), w(w)
    {}
};

struct vec2 {
    float x, y;
    vec2(float x = 0, float y = 0):
        x(x), y(y)
    {}
    vec2 yx() const { return vec2(y, x); }
    vec4 xyyx() const { return vec4(x, y, y, x); }
};

vec2 operator *(const vec2 &a, float s) { return vec2(a.x * s, a.y * s); }
vec2 operator +(const vec2 &a, float s) { return vec2(a.x + s, a.y + s); }
vec2 operator *(float s, const vec2 &a) { return a * s; }
vec2 operator +(const vec2 &a, const vec2 &b) { return vec2(a.x + b.x, a.y + b.y); }
vec2 operator -(const vec2 &a, const vec2 &b) { return vec2(a.x - b.x, a.y - b.y); }
vec2 operator *(const vec2 &a, const vec2 &b) { return vec2(a.x * b.x, a.y * b.y); }
vec2 operator /(const vec2 &a, const vec2 &b) { return vec2(a.x / b.x, a.y / b.y); }
vec2 operator /(const vec2 &a, float s) { return vec2(a.x / s, a.y / s); }
float dot(const vec2 &a, const vec2 &b) { return a.x * b.x + a.y * b.y; }
vec2 abs(const vec2 &a) { return vec2(fabsf(a.x), fabsf(a.y)); }
vec2& operator +=(vec2 &a, const vec2 &b) { a = a + b; return a;}
vec2& operator +=(vec2 &a, float s) { a = a + s; return a; }
vec2 cos(const vec2 &a) { return vec2(cosf(a.x), cosf(a.y)); }
vec4 sin(const vec4 &a) { return vec4(sinf(a.x), sinf(a.y), sinf(a.z), sinf(a.w)); }
vec4 cos(const vec4 &a) { return vec4(cosf(a.x), cosf(a.y), cosf(a.z), cosf(a.w)); }
vec4 exp(const vec4 &a) { return vec4(expf(a.x), expf(a.y), expf(a.z), expf(a.w)); }
vec4 tanh(const vec4 &a) { return vec4(tanhf(a.x), tanhf(a.y), tanhf(a.z), tanhf(a.w)); }
vec4 operator +(const vec4 &a, float s) { return vec4(a.x + s, a.y + s, a.z + s, a.w + s); }
vec4 operator *(const vec4 &a, float s) { return vec4(a.x * s, a.y * s, a.z * s, a.w * s); }
vec4 operator *(float s, const vec4 &a) { return a * s; }
vec4 operator +(const vec4 &a, const vec4 &b) { return vec4(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w); }
vec4& operator +=(vec4 &a, const vec4 &b) { a = a + b; return a; }
vec4 operator -(float s, const vec4 &a) { return vec4(s - a.x, s - a.y, s - a.z, s - a.w); }
vec4 operator /(const vec4 &a, const vec4 &b) { return vec4(a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w); }

int plasma(const char* outputFolderName, int frame) {
    char buf[256];
    snprintf(buf, sizeof(buf), "%s/output-%03d.ppm", outputFolderName, frame);
    const char *output_path = buf;
    FILE *f = fopen(output_path, "wb");
    if (f == NULL) {
        printf("Error opening file\n");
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
            for(; i.y++ < 8.0; o += (sin(v.xyyx()) + 1.0) * abs(v.x - v.y)) {
                v += cos(v.yx() * i.y + i + t) / i.y + 0.7;
            }
            o = tanh(5.0 * exp(l.x - 4.0 - p.y * vec4(-1,1,2,0)) / o);
            fputc((o.x * 255), f);
            fputc((o.y * 255), f);
            fputc((o.z * 255), f);
        }
    }
    fclose(f);
    printf("Generated %3dx%3d image to %s\n", w, h, output_path);
    return 0;
}

int main(int argc, char *argv[]) {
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

    const int maxFrame = 240;
    int numThreads = std::thread::hardware_concurrency();
    if (numThreads == 0) {
        numThreads = 1;
    }
    std::vector<std::thread> threads;
    std::atomic<int> currentFrame{0};

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < numThreads; i++) {
        threads.emplace_back([&]() {
            while (true) {
                int frame = currentFrame.fetch_add(1);
                if (frame >= maxFrame) {
                    break;
                }
                int error = plasma(outputFolderName, frame);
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

    std::chrono::milliseconds ms = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed);
    printf("Time taken: %d milliseconds\n", ms.count());
    
    printf("All frames generated successfully.\n");
    return 0;
}

// Time taken: 21.158850 seconds
// Time taken: 21158 milliseconds
