#pragma once

#include "vec.hpp"

template <typename T>
class Rect;

using Recti = Rect<int>;

template <typename T>
class Rect
{
public:
    Rect() = default;
    Rect(Vec2<T> pos, Vec2<T> size);
    Rect(T x, T y, T w, T h);
    static Rect Intersection(const Rect& r1, const Rect& r2);

    bool Contains(Vec2<T> p);
    bool Contains(const Rect& r);
    bool Overlap(const Rect& r);
    Rect Intersection(const Rect& r)
    {
        return Intersection(*this, r);
    }

    Vec2<T> pos;
    Vec2<T> size;
};

template <typename T>
Rect<T>::Rect(T x, T y, T w, T h)
    : pos(x, y)
    , size(w, h)
{
}
template <typename T>
Rect<T>::Rect(Vec2<T> pos, Vec2<T> size)
    : pos(pos)
    , size(size)
{
}
template <typename T>
bool Rect<T>::Overlap(const Rect& r2)
{
    return (
        pos.x < r2.pos.x + r2.size.x && pos.x + size.x > r2.pos.x && pos.y < r2.pos.y + r2.size.y
        && pos.y + size.y > r2.pos.y
    );
}

template <typename T>
bool Rect<T>::Contains(Vec2<T> p)
{
    return (p.x >= pos.x && p.x <= pos.x + size.x && p.y >= pos.y && p.y <= pos.y + size.y);
}
template <typename T>
bool Rect<T>::Contains(const Rect& r)
{
    return r.pos.x >= pos.x && r.pos.y >= pos.y && r.pos.x + r.size.x <= pos.x + size.x
        && r.pos.y + r.size.y <= pos.y + size.y;
}

template <typename T>
Rect<T> Rect<T>::Intersection(const Rect& r1, const Rect& r2)
{
    Rect r;
    if (r1.Overlap(r2))
    {
        r.pos.x     = std::max(r1.pos.x, r2.pos.x);
        r.pos.y     = std::max(r1.pos.y, r2.pos.y);
        int outer_x = std::min(r1.pos.x + r1.size.x, r2.pos.x + r2.size.x);
        int outer_y = std::min(r1.pos.y + r1.size.y, r2.pos.y + r2.size.y);
        r.size.x    = abs(outer_x - r.pos.x);
        r.size.y    = abs(outer_y - r.pos.y);
    }
    return r;
}
