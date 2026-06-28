#pragma once

#include "vec.hpp"

template <typename T>
class Rect;

using Recti = Rect<int>;

template <typename T>
class Rect
{
public:
    Rect();
    Rect(T x, T y, T w, T h) : x(x), y(y), w(w), h(h){}
    Rect(const Vec2<T>& pos, const Vec2<T>& dim);
    static bool Overlap(const Rect& r1, const Rect& r2);
    static bool Contains(const Rect& r, Vec2<T> p);
    static Rect Intersection(const Rect& r1, const Rect& r2);

    bool        Contains(Vec2<T> p) { return Contains(*this, p); }
    bool        Overlap(const Rect& r) { return Overlap(*this, r); }
    Rect        Intersection(const Rect& r) { return Intersection(*this, r); }

    T x = 0;
    T y = 0;
    T w = 0;
    T h = 0;
};

template <typename T>
bool Rect<T>::Overlap(const Rect& r1, const Rect& r2)
{
    return (r1.x < r2.x + r2.w && r1.x + r1.w > r2.x && r1.y < r2.y + r2.h && r1.y + r1.h > r2.y);
}

template <typename T>
bool Rect<T>::Contains(const Rect& r, Vec2<T> p)
{
    return (p.x >= r.x && p.x <= r.x + r.w && p.y >= r.y && p.y <= r.y + r.h);
}

template <typename T>
Rect<T> Rect<T>::Intersection(const Rect& r1, const Rect& r2)
{
    Rect r;
    if (Overlap(r1, r2))
    {
        r.x         = std::max(r1.x, r2.x);
        r.y         = std::max(r1.y, r2.y);
        int outer_x = std::min(r1.x + r1.w, r2.x + r2.w);
        int outer_y = std::min(r1.y + r1.h, r2.y + r2.h);
        r.w         = abs(outer_x - r.x);
        r.h         = abs(outer_y - r.y);
    }
    return r;
}
