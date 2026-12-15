#ifndef VECTORS_H
#define VECTORS_H


#include <cstdint>
#include <cmath>

template <typename T>
struct IVector2
{
    T x; T y;
    static IVector2<T> zero;

    // IVector2(T x, T y): x(x), y(y){}
    // IVector2(const IVector2<T>& other): x(other.x), y(other.y){}

    // template <typename U>
    // IVector2(const IVector2<U>& other): 
    //     x(static_cast<T>(other.x)), y(static_cast<T>(other.y)) {}

    IVector2& operator=(const IVector2<T>& other) { x = other.x; y = other.y; return *this; }
    IVector2 operator+(const IVector2<T>& other) const { return { x + other.x, y + other.y }; }
    IVector2 operator-(const IVector2<T>& other) const { return { x - other.x, y - other.y }; }

    IVector2 operator*(const T scale) const { return { x * scale, y * scale }; }
    IVector2 operator/(const T scale) const { return { x / scale, y / scale }; }

    IVector2& operator+=(const IVector2<T>& other) { x += other.x; y += other.y;  return *this; }
    IVector2& operator-=(const IVector2<T>& other) { x -= other.x; y -= other.y; return *this; }
    bool operator==(const IVector2<T>& other) const { return x == other.x && y == other.y; }

    IVector2 GetABS() { return IVector2{ std::abs(x), std::abs(y) }; }
    void ABS() { x = std::abs(x);  y = std::abs(y);}

    static constexpr IVector2 Zero() noexcept
    {
        return IVector2(T{ 0 }, T{ 0 });
    }
};

using Vector2Int = IVector2<int>;
using Vector2UInt = IVector2<unsigned int>;
using Vector2Float = IVector2<float>;

namespace Vector2Util
{
    template <typename T>
    T LengthSquared(const IVector2<T>& v) { return v.x * v.x + v.y * v.y; }

    template<typename T>
    float Length(const IVector2<T>& v) { return std::sqrt(static_cast<float>(LengthSquared(v))); }

    template<typename T>
    T DistanceSquared(const IVector2<T>& a, const IVector2<T>& b)
    {
        IVector2<T> dvec = a - b;
        return LengthSquared(dvec);
    }

    template<typename T>
    T Distance(const IVector2<T>& a, const IVector2<T>& b)
    {
        IVector2<T> dvec = a - b;
        return Length(dvec);
    }

    template<typename T>
    IVector2<float> Normalize(const IVector2<T>& v)
    {
        const float lengthSq = Vector2Util::LengthSquared(v);
        if (lengthSq <= 0.000025f) return { 0.0f, 0.0f };
        const float invLength = 1.0f / std::sqrt(lengthSq);
        IVector2<float> floatVec = v;
        return floatVec * invLength;
    }
};



template <typename T>
struct IVector3
{
    T x; T y; T z;

    IVector3& operator=(const IVector3<T>& other) { x = other.x; y = other.y; z = other.z; return *this; }
    IVector3 operator+(const IVector3<T>& other) const { return { x + other.x, y + other.y , z + other.z}; }
    IVector3 operator-(const IVector3<T>& other) const { return { x - other.x, y - other.y , z - other.z}; }

    IVector3 operator*(const T scale) const { return { x * scale, y * scale, z * scale}; }
    IVector3 operator/(const T scale) const { return { x / scale, y / scale, z / scale}; }

    IVector3& operator+=(const IVector3<T>& other) { x += other.x; y += other.y; z += other.z; return *this; }
    IVector3& operator-=(const IVector3<T>& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }
    bool operator==(const IVector3<T>& other) const { return x == other.x && y == other.y && z == other.z; }

    IVector3 GetABS() { return IVector3{ std::abs(x), std::abs(y), std::abs(z) }; }
    void ABS() { x = std::abs(x); y = std::abs(y); z = std::abs(z); }


    static constexpr IVector3 Zero() noexcept
    {
        return IVector3(T{ 0 }, T{ 0 }, T{ 0 });
    }
};


using Vector3Int = IVector3<int>;
using Vector3Float = IVector3<float>;


namespace Vector3Util
{
    template <typename T>
    T LengthSquared(const IVector3<T>& v) noexcept { return v.x * v.x + v.y * v.y + v.z * v.z; }

    template<typename T>
    float Length(const IVector3<T>& v) { return std::sqrt(static_cast<float>(LengthSquared(v))); }

    template<typename T>
    T DistanceSquared(const IVector3<T>& a, const IVector3<T>& b)
    {
        IVector3<T> dvec = a - b;
        return LengthSquared(dvec);
    }

    template<typename T>
    T Distance(const IVector3<T>& a, const IVector3<T>& b)
    {
        IVector3<T> dvec = a - b;
        return Length(dvec);
    }

    template<typename T>
    IVector3<float> Normalize(const IVector3<T>& v)
    {
        const float lengthSq = LengthSquared(v);
        if (lengthSq <= 0.000025f) return { 0.0f, 0.0f, 0.0f };
        const float invLength = 1.0f / std::sqrt(lengthSq);
        IVector3<float> floatVec = v;
        return floatVec * invLength;
    }

    template<typename T>
    float Dot(const IVector3<T>& a, const IVector3<T>& b) noexcept
    {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }
};



template <typename T>
struct IVector4
{
    T x; T y; T z; T w;

    IVector4& operator=(const IVector4<T>& other) { x = other.x; y = other.y; z = other.z; w = other.w; return *this; }
    IVector4 operator+(const IVector4<T>& other) const { return { x + other.x, y + other.y , z + other.z, w + other.w}; }
    IVector4 operator-(const IVector4<T>& other) const { return { x - other.x, y - other.y , z - other.z, w - other.w}; }

    IVector4 operator*(const T scale) const { return { x * scale, y * scale, z * scale, w * scale }; }
    IVector4 operator/(const T scale) const { return { x / scale, y / scale, z / scale, w / scale}; }

    IVector4& operator+=(const IVector4<T>& other) { x += other.x; y += other.y; z += other.z; w += other.w; return *this; }
    IVector4& operator-=(const IVector4<T>& other) { x -= other.x; y -= other.y; z -= other.z; w -= other.w; return *this; }
    bool operator==(const IVector4<T>& other) const { return x == other.x && y == other.y && z == other.z && w == other.w; }


    static constexpr IVector4 Zero() noexcept
    {
        return IVector4(T{ 0 }, T{ 0 }, T{ 0 }, T{ 0 });
    }
};

using Vector4Int = IVector4<int>;
using Vector4Float = IVector4<float>;
using Quaternion = IVector4<float>;



#endif