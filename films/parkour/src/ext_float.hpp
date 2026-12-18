#pragma once
// Four- and two-wide floats.
//
// Clang keeps ext_vector_type, which is what the macOS renders were built with.
// Other C++20 compilers get the same elementwise arithmetic on a small struct.
// Copies of this header live next to the studies and films that include it;
// keep those copies identical.

namespace cxxext {

#if defined(__clang__)

using Float4 = float __attribute__((ext_vector_type(4)));
using Float2 = float __attribute__((ext_vector_type(2)));

__attribute__((always_inline)) inline Float4 lane_max(Float4 a, Float4 b) {
    return __builtin_elementwise_max(a, b);
}
__attribute__((always_inline)) inline Float4 lane_gt_sel(Float4 rate, Float4 best, Float4 yes, Float4 no) {
    return rate > best ? yes : no;
}

#else

struct Float4 {
    float x, y, z, w;
    Float4() : x(0), y(0), z(0), w(0) {}
    Float4(float s) : x(s), y(s), z(s), w(s) {}
    Float4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    float& operator[](int i) {
        if (i <= 0) return x;
        if (i == 1) return y;
        if (i == 2) return z;
        return w;
    }
    float operator[](int i) const {
        if (i <= 0) return x;
        if (i == 1) return y;
        if (i == 2) return z;
        return w;
    }
};

struct Float2 {
    float x, y;
    Float2() : x(0), y(0) {}
    Float2(float s) : x(s), y(s) {}
    Float2(float x, float y) : x(x), y(y) {}
    float& operator[](int i) { return i <= 0 ? x : y; }
    float operator[](int i) const { return i <= 0 ? x : y; }
};

inline Float4 operator+(Float4 a, Float4 b) { return {a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w}; }
inline Float4 operator-(Float4 a, Float4 b) { return {a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w}; }
inline Float4 operator*(Float4 a, Float4 b) { return {a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w}; }
inline Float4 operator/(Float4 a, Float4 b) { return {a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w}; }
inline Float4 operator-(Float4 a) { return {-a.x, -a.y, -a.z, -a.w}; }
inline Float4 operator*(Float4 a, float s) { return {a.x * s, a.y * s, a.z * s, a.w * s}; }
inline Float4 operator*(float s, Float4 a) { return a * s; }
inline Float4 operator/(Float4 a, float s) { return {a.x / s, a.y / s, a.z / s, a.w / s}; }
inline Float4 operator+(Float4 a, float s) { return {a.x + s, a.y + s, a.z + s, a.w + s}; }
inline Float4 operator+(float s, Float4 a) { return a + s; }
inline Float4 operator-(Float4 a, float s) { return {a.x - s, a.y - s, a.z - s, a.w - s}; }
inline Float4 operator-(float s, Float4 a) { return {s - a.x, s - a.y, s - a.z, s - a.w}; }
inline Float4& operator+=(Float4& a, Float4 b) { return a = a + b; }
inline Float4& operator+=(Float4& a, float s) { return a = a + s; }
inline Float4& operator-=(Float4& a, Float4 b) { return a = a - b; }
inline Float4& operator*=(Float4& a, Float4 b) { return a = a * b; }
inline Float4& operator*=(Float4& a, float s) { return a = a * s; }
inline Float4& operator/=(Float4& a, float s) { return a = a / s; }

inline Float2 operator+(Float2 a, Float2 b) { return {a.x + b.x, a.y + b.y}; }
inline Float2 operator-(Float2 a, Float2 b) { return {a.x - b.x, a.y - b.y}; }
inline Float2 operator*(Float2 a, Float2 b) { return {a.x * b.x, a.y * b.y}; }
inline Float2 operator*(Float2 a, float s) { return {a.x * s, a.y * s}; }
inline Float2 operator*(float s, Float2 a) { return a * s; }
inline Float2 operator+(Float2 a, float s) { return {a.x + s, a.y + s}; }
inline Float2 operator-(Float2 a, float s) { return {a.x - s, a.y - s}; }
inline Float2& operator+=(Float2& a, Float2 b) { return a = a + b; }
inline Float2& operator*=(Float2& a, float s) { return a = a * s; }

inline Float4 lane_max(Float4 a, Float4 b) {
    return {a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z, a.w > b.w ? a.w : b.w};
}
inline Float4 lane_gt_sel(Float4 rate, Float4 best, Float4 yes, Float4 no) {
    return {rate.x > best.x ? yes.x : no.x, rate.y > best.y ? yes.y : no.y,
            rate.z > best.z ? yes.z : no.z, rate.w > best.w ? yes.w : no.w};
}

#endif

}
