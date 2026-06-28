#pragma once

// ==================== Graphics ====================

#include "math/vec.hpp"
#include <cassert>
#include <cstdint>
#include <vector>

template <typename T>
struct Color
{
    Color()             = default;
    Color(const Color&) = default;
    Color(T c)
        : value(c) { };
    Color& operator=(T c)
    {
        value = c;
        return *this;
    }
    static Color Blend(Color c1, Color c2);

    T value;
};

template <typename T>
struct Bitmap
{
public:
    Bitmap()              = default;
    Bitmap(const Bitmap&) = default;
    Bitmap(Vec2<int> dim)
        : dim_(Vec2<uint16_t>(dim.x, dim.y))
    {
        data_.resize(dim.x * dim.y);
    }
    T& operator[](uint32_t index)
    {
        assert(index < data_.size() && "Index out of bounds");
        return data_[index];
    }
    T*        GetData() { return data_.data(); }
    const T*  GetData() const { return data_.data(); }
    size_t    GetBytes() const { return data_.size() * sizeof(T); }
    Vec2<int> GetDim() const { return Vec2<int>(dim_.x, dim_.y); }
    int       GetWidth() const { return dim_.x; }
    int       GetHeight() const { return dim_.y; }
    uint32_t  GetIndex(Vec2i p) const { return p.x + p.y * dim_.x; }
    bool      IsPosValid(Vec2i p) const { return p.x >= 0 && p.x < dim_.x && p.y >= 0 && p.y < dim_.y; }
    T         GetPixel(Vec2i p) const
    {
        assert(IsPosValid(p));
        return data_[GetIndex(p)];
    }
    T&         GetPixel(Vec2i p)
    {
        assert(IsPosValid(p));
        return data_[GetIndex(p)];
    }

protected:
    std::vector<T> data_;
    Vec2<uint16_t> dim_;
};

// ==================================================
