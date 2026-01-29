#ifndef VEC_2_H
#define VEC_2_H

#include <cmath>

#include "vec4.h"

struct vec2 {
    float x, y;
    vec2(float x = 0, float y = 0):
        x(x), y(y)
    {}

    vec2 xy() const {
        return vec2(x, y);
    }

    vec2 yx() const {
        return vec2(y, x);
    }

    vec4 xyyx() const {
        return vec4(x, y, y, x);
    }
};

inline vec2 operator +(const vec2 &a, float s) {
    return vec2(a.x + s, a.y + s);
}

inline vec2 operator +(const vec2 &a, const vec2 &b) {
    return vec2(a.x + b.x, a.y + b.y);
}

inline vec2 operator *(const vec2 &a, float s) {
    return vec2(a.x * s, a.y * s);
}

inline vec2 operator *(float s, const vec2 &a) {
    return a * s;
}

inline vec2 operator *(const vec2 &a, const vec2 &b) {
    return vec2(a.x * b.x, a.y * b.y);
}

inline vec2 operator -(const vec2 &a, const vec2 &b) {
    return vec2(a.x - b.x, a.y - b.y);
}

inline vec2 operator /(const vec2 &a, const vec2 &b) {
    return vec2(a.x / b.x, a.y / b.y);
}

inline vec2 operator /(const vec2 &a, float s) {
    return vec2(a.x / s, a.y / s);
}

inline float dot(const vec2 &a, const vec2 &b) {
    return a.x * b.x + a.y * b.y;
}

inline float length(const vec2 &a) {
    return sqrt(pow(a.x, 2) + pow(a.y, 2));
}

inline vec2 abs(const vec2 &a) {
    return vec2(fabsf(a.x), fabsf(a.y));
}

inline vec2& operator +=(vec2 &a, const vec2 &b) {
    a = a + b;
    return a;
}

inline vec2& operator +=(vec2 &a, float s) {
    a = a + s;
    return a;
}

inline vec2 cos(const vec2 &a) {
    return vec2(cosf(a.x), cosf(a.y));
}

inline vec2 sin(const vec2 &a) {
    return vec2(sinf(a.x), sinf(a.y));
}

inline vec2 round(const vec2 &a) {
    return vec2(round(a.x), round(a.y));
}

inline vec2 ceil(const vec2 &a) {
    return vec2(ceilf(a.x), ceilf(a.y));
}

inline vec2 fract(const vec2 &a) {
    return vec2(a.x - floorf(a.x), a.y - floorf(a.y));
}

#endif
