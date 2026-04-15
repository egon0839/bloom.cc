#pragma once
#include <cmath>

struct Vector3 {
    float x = 0.f, y = 0.f, z = 0.f;
    
    Vector3() = default;
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    
    float Length() const { return std::sqrt(x*x + y*y + z*z); }
    float Length2D() const { return std::sqrt(x*x + y*y); }
    float DistTo(const Vector3& other) const { return (*this - other).Length(); }
    
    Vector3 Normalized() const {
        float len = Length();
        return len > 0 ? Vector3(x/len, y/len, z/len) : Vector3();
    }
    
    Vector3 operator-(const Vector3& o) const { return Vector3(x - o.x, y - o.y, z - o.z); }
    Vector3 operator+(const Vector3& o) const { return Vector3(x + o.x, y + o.y, z + o.z); }
    Vector3 operator*(float f) const { return Vector3(x * f, y * f, z * f); }
    
    void Clamp() {
        while (x > 89.f) x -= 180.f;
        while (x < -89.f) x += 180.f;
        y = std::fmod(y, 360.f);
    }
    
    float Dot(const Vector3& o) const { return x*o.x + y*o.y + z*o.z; }
    
    bool ToScreen(float matrix[16], int screenW, int screenH, Vector3& out);
};