#ifndef VEC_4_H
#define VEC_4_H

#include "vec2.h"

struct vec4 {
    float x, y, z, w;
    vec4(float x = 0, float y = 0, float z = 0, float w = 0):
        x(x), y(y), z(z), w(w)
    {}
};

inline vec4 sin(const vec4 &a) {
    return vec4(sinf(a.x), sinf(a.y), sinf(a.z), sinf(a.w));
}

inline vec4 cos(const vec4 &a) {
    return vec4(cosf(a.x), cosf(a.y), cosf(a.z), cosf(a.w));
}

inline vec4 exp(const vec4 &a) {
    return vec4(expf(a.x), expf(a.y), expf(a.z), expf(a.w));
}

inline vec4 tanh(const vec4 &a) {
    return vec4(tanhf(a.x), tanhf(a.y), tanhf(a.z), tanhf(a.w));
}

inline vec4 operator +(const vec4 &a, float s) {
    return vec4(a.x + s, a.y + s, a.z + s, a.w + s);
}

inline vec4 operator +(float s, const vec4 &a) {
    return vec4(a.x + s, a.y + s, a.z + s, a.w + s);
}

inline vec4 operator *(const vec4 &a, float s) {
    return vec4(a.x * s, a.y * s, a.z * s, a.w * s);
}

inline vec4 operator *(const vec4 &a, const vec4 &b) {
    return vec4(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w);
}

inline vec4 operator *(float s, const vec4 &a) {
    return a * s;
}

inline vec4 operator +(const vec4 &a, const vec4 &b) {
    return vec4(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w);
}

inline vec4& operator +=(vec4 &a, const vec4 &b) {
    a = a + b;
    return a;
}

inline vec4& operator *=(vec4 &a, const vec4 &b) {
    a = a * b;
    return a;
}

inline vec4 operator -(float s, const vec4 &a) {
    return vec4(s - a.x, s - a.y, s - a.z, s - a.w);
}

inline vec4 operator /(const vec4 &a, const vec4 &b) {
    return vec4(a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w);
}

inline vec4 operator /(const vec4 &a, float s) {
    return vec4(a.x / s, a.y / s, a.z / s, a.w / s);
}

inline vec4 operator /(float s, const vec4 &a) {
    return vec4(a.x / s, a.y / s, a.z / s, a.w / s);
}

inline vec4 abs(const vec4 &a) {
    return vec4(abs(a.x), abs(a.y), abs(a.z), abs(a.w));
}

inline vec4 max(const vec4 &a, float s) {
    return vec4(fmax(a.x, s), fmax(a.y, s), fmax(a.z, s), fmax(a.w, s));
}

#endif
