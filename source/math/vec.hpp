#pragma once
#include <math.h>

template<typename T> struct Vector2;
template<typename T> struct Vector3;
template<typename T> struct Vector4;


template<typename T>
using Vec2 = Vector2<T>;
template<typename T>
using Vec3 = Vector3<T>;
template<typename T>
using Vec4 = Vector4<T>;
// Type T should implement Sqrt
using Vec2i = Vec2<int>;
using Vec2f = Vec2<float>;

#ifndef PI
#define PI 3.14159265359f
#endif

// ========== Implementing sqrt ==========
// inline float sqrt(float x)
// {
//     return sqrtf(x);
// }
// =======================================


template<typename T>
struct Vector2
{
    T x = 0;
    T y = 0;
    Vector2() = default;
    constexpr Vector2(T x, T y);
    static Vector2 LineIntersect(Vector2 a, Vector2 b, Vector2 c, Vector2 d);
};
template<typename T>
struct Vector3
{
    T x = 0;
    T y = 0;
    T z = 0;
    Vector3() = default;
    constexpr Vector3(T x, T y, T z);
    static Vector3 PlaneIntersect(const Vector3& plane_p, const Vector3& plane_n, const Vector3& line_s, const Vector3& line_f);
};
template<typename T>
struct Vector4
{
    T x = 0;
    T y = 0;
    T z = 0;
    T w = 0;
    Vector4() = default;
    constexpr Vector4(T x, T y, T z, T w);
};

template<typename T>
constexpr Vector2<T>::Vector2(T x, T y): x(x), y(y){}
template<typename T>
constexpr Vector2<T> operator+(Vector2<T> a, Vector2<T> b)
{
    return Vector2<T>
    (
         a.x + b.x,
         a.y + b.y
    );
}
template<typename T>
constexpr Vector2<T> operator-(Vector2<T> a, Vector2<T> b)
{
    return Vector2<T>
    (
         a.x - b.x,
         a.y - b.y
    );
}
template<typename T>
constexpr Vector2<T> operator*(Vector2<T> a, Vector2<T> b)
{
    return Vector2<T>
    (
         a.x * b.x,
         a.y * b.y
    );
}
template<typename T>
constexpr Vector2<T> operator*(T s, Vector2<T> b)
{
    return Vector2<T>
    (
         s * b.x,
         s * b.y
    );
}
template<typename T>
constexpr Vector2<T> operator*(Vector2<T> b, T s)
{
    return Vector2<T>
    (
         b.x * s,
         b.y * s
    );
}
template<typename T>
constexpr Vector2<T> operator/(Vector2<T> a, Vector2<T> b)
{
    return Vector2<T>
    (
         a.x / b.x,
         a.y / b.y
    );
}
template<typename T>
constexpr Vector2<T> operator/(Vector2<T> a, T s)
{
    return Vector2<T>
    (
         a.x / s,
         a.y / s
    );
}

template<typename T>
constexpr Vector3<T>::Vector3(T x, T y, T z): x(x), y(y), z(z){}
template<typename T>
constexpr Vector3<T> operator+(Vector3<T> a, Vector3<T> b)
{
    return Vector3<T>
    (
         a.x + b.x,
         a.y + b.y,
         a.z + b.z
    );
}
template<typename T>
constexpr Vector3<T> operator-(Vector3<T> a, Vector3<T> b)
{
    return Vector3<T>
    (
         a.x - b.x,
         a.y - b.y,
         a.z - b.z
    );
}
template<typename T>
constexpr Vector3<T> operator*(Vector3<T> a, Vector3<T> b)
{
    return Vector3<T>
    (
         a.x * b.x,
         a.y * b.y,
         a.z * b.z
    );
}
template<typename T>
constexpr Vector3<T> operator*(T s, Vector3<T> b)
{
    return Vector3<T>
    (
         s * b.x,
         s * b.y,
         s * b.z
    );
}
template<typename T>
constexpr Vector3<T> operator*(Vector3<T> b, T s)
{
    return Vector3<T>
    (
         b.x * s,
         b.y * s,
         b.z * s
    );
}
template<typename T>
constexpr Vector3<T> operator/(Vector3<T> a, Vector3<T> b)
{
    return Vector3<T>
    (
         a.x / b.x,
         a.y / b.y,
         a.z / b.z
    );
}
template<typename T>
constexpr Vector3<T> operator/(Vector3<T> a, T s)
{
    return Vector3<T>
    (
         a.x / s,
         a.y / s,
         a.z / s
    );
}


template<typename T>
constexpr Vector4<T>::Vector4(T x, T y, T z, T w): x(x), y(y), z(z), w(w){}
template<typename T>
constexpr Vector4<T> operator+(Vector4<T> a, Vector4<T> b)
{
    return Vector4<T>
    (
         a.x + b.x,
         a.y + b.y,
         a.z + b.z,
         a.w + b.w
    );
}
template<typename T>
constexpr Vector4<T> operator-(Vector4<T> a, Vector4<T> b)
{
    return Vector4<T>
    (
         a.x - b.x,
         a.y - b.y,
         a.z - b.z,
         a.w - b.w
    );
}
template<typename T>
constexpr Vector4<T> operator*(Vector4<T> a, Vector4<T> b)
{
    return Vector4<T>
    (
         a.x * b.x,
         a.y * b.y,
         a.z * b.z,
         a.w * b.w
    );
}
template<typename T>
constexpr Vector4<T> operator*(T s, Vector4<T> b)
{
    return Vector4<T>
    (
         s * b.x,
         s * b.y,
         s * b.z,
         s * b.w
    );
}
template<typename T>
constexpr Vector4<T> operator*(Vector4<T> b, T s)
{
    return Vector4<T>
    (
         b.x * s,
         b.y * s,
         b.z * s,
         b.w * s
    );
}
template<typename T>
constexpr Vector4<T> operator/(Vector4<T> a, Vector4<T> b)
{
    return Vector4<T>
    (
         a.x / b.x,
         a.y / b.y,
         a.z / b.z,
         a.w / b.w
    );
}
template<typename T>
constexpr Vector4<T> operator/(Vector4<T> a, T s)
{
    return Vector4<T>
    (
         a.x / s,
         a.y / s,
         a.z / s,
         a.w / s
    );
}

template<typename T>
constexpr T Dot(Vector2<T> a, Vector2<T> b)
{
    return a.x * b.x + a.y * b.y;
}
template<typename T>
constexpr T Dot(Vector3<T> a, Vector3<T> b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
template<typename T>
constexpr T Dot(Vector4<T> a, Vector4<T> b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

template<typename T>
constexpr T Length(Vector2<T> a)
{
    T s = Dot(a,a);
    return sqrt(s);
}
template<typename T>
constexpr T Length(Vector3<T> a)
{
    T s = Dot(a,a);
    return sqrt(s);
}
template<typename T>
constexpr T Length(Vector4<T> a)
{
    T s = Dot(a,a);
    return sqrt(s);
}

template<typename T>
constexpr Vector2<T> Normalize(Vector2<T> a)
{
    T d = Length(a);
    if(d)
    {
        return a / d;
    }
    return Vector2<T>();
}
template<typename T>
constexpr Vector3<T> Normalize(Vector3<T> a)
{
    T d = Length(a);
    if(d)
    {
        return a / d;
    }
    return Vector3<T>();
}
template<typename T>
constexpr Vector4<T> Normalize(Vector4<T> a)
{
    T d = Length(a);
    if(d)
    {
        return a / d;
    }
    return Vector4<T>();
}

// This 2D cross product returns the z coordinate. POSITIVE value
// means b is to the left of a. NEGATIVE means b is to the right of a.
template<typename T>
constexpr T Cross(Vector2<T> a, Vector2<T> b)
{
    return a.x * b.y - a.y * b.x;
}

// 3D vector cross product. Returns perpendicular vector with length |a||b|sin(x)
template<typename T>
constexpr Vector3<T> Cross(Vector3<T> a, Vector3<T> b)
{
    return Vector3<T>
    (
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

template<typename T>
inline Vector2<T> Vector2<T>::LineIntersect(Vector2<T> a, Vector2<T> b, Vector2<T> c, Vector2<T> d)
{
    Vector2<T> ab = b-a;
    Vector2<T> cd = d-a;
    Vector2<T> ca = a-c;
    T denom = T(1) / Cross(ab, cd);
    T t1 = Cross(ca, cd) * denom;
    T t2 = Cross(ab, ca) * denom;
    return Vector2<T>
    (
        a + t1 * ab,
        c + t2 * cd
    );
}

template<typename T>
inline Vector3<T> Vector3<T>::PlaneIntersect(const Vector3& c, const Vector3& n, const Vector3& a, const Vector3& b)
{
    Vector3 ac = c-a;
    Vector3 ab = b-a;
    Vector3 p = a + Dot(n, ac) / Dot(n, ab) * ab;
    return p;
}
