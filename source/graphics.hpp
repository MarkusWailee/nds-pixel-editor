#pragma once

// ==================== Graphics ====================

#include "math/vec.hpp"
#include "math/rect.hpp"
#include <cassert>
#include <cstdint>
#include <vector>

template <typename T>
T Min(T a, T b)
{
    return std::min(a, b);
}
template <typename T>
Vec2<T> Min(Vec2<T> a, Vec2<T> b)
{
    return Vec2<T>(Min(a.x, b.x), Min(a.y, b.y));
}
template <typename T>
T Max(T a, T b)
{
    return std::max(a, b);
}
template <typename T>
Vec2<T> Max(Vec2<T> a, Vec2<T> b)
{
    return Vec2<T>(Max(a.x, b.x), Max(a.y, b.y));
}
template<typename T>
T Clamp(T v, T minimum, T maximum)
{
	return Min(maximum, Max(minimum, v));
}

template <typename T>
struct Bitmap
{
public:
    Bitmap()              = default;
    Bitmap(const Bitmap&) = default;
    Bitmap(Vec2<int> dim);
    T&        operator[](uint32_t index);
    T*        GetData();
    const T*  GetData() const;
    size_t    GetBytes() const;
    Vec2<int> GetDim() const;
    int       GetWidth() const;
    int       GetHeight() const;
    uint32_t  GetIndex(Vec2i p) const;
    bool      IsPosValid(Vec2i p) const;
    T         GetPixel(Vec2i p) const;
    T&        GetPixel(Vec2i p);
    ;

protected:
    std::vector<T> data_;
    Vec2<uint16_t> dim_;
};

template <typename T>
struct BitmapCanvas : public Bitmap<T>
{
    BitmapCanvas() = default;
    BitmapCanvas(Recti rect);
    Recti GetRect() const;

	// Draws a line onto bitmap
    Recti DrawLine(Vec2i p1, Vec2i p2, int thickness, T value);
	// Draws a box onto bitmap
    Recti DrawBox(Recti r, T value);
	// Draws a bitmap onto bitmap
    void  DrawBitmap(Vec2i p, const Bitmap<T>& bitmap);

    // Removes excess empty pixels
    // and shrinks to the smallest rectangle possible
    void Shrink();

    Vec2i pos;
};

// ==============================
// Bitmap Implementation
// ==============================
template <typename T>
Bitmap<T>::Bitmap(Vec2<int> dim)
    : dim_(Vec2<uint16_t>(dim.x, dim.y))
{
    data_.resize(dim.x * dim.y);
}
template <typename T>
T& Bitmap<T>::operator[](uint32_t index)
{
    assert(index < data_.size() && "Index out of bounds");
    return data_[index];
}
template <typename T>
T* Bitmap<T>::GetData()
{
    return data_.data();
}
template <typename T>
const T* Bitmap<T>::GetData() const
{
    return data_.data();
}
template <typename T>
size_t Bitmap<T>::GetBytes() const
{
    return data_.size() * sizeof(T);
}
template <typename T>
Vec2<int> Bitmap<T>::GetDim() const
{
    return Vec2<int>(dim_.x, dim_.y);
}
template <typename T>
int Bitmap<T>::GetWidth() const
{
    return dim_.x;
}
template <typename T>
int Bitmap<T>::GetHeight() const
{
    return dim_.y;
}
template <typename T>
uint32_t Bitmap<T>::GetIndex(Vec2i p) const
{
    return p.x + p.y * dim_.x;
}
template <typename T>
bool Bitmap<T>::IsPosValid(Vec2i p) const
{
    return p.x >= 0 && p.x < dim_.x && p.y >= 0 && p.y < dim_.y;
}
template <typename T>
T Bitmap<T>::GetPixel(Vec2i p) const
{
    assert(IsPosValid(p));
    return data_[GetIndex(p)];
}
template <typename T>
T& Bitmap<T>::GetPixel(Vec2i p)
{
    assert(IsPosValid(p));
    return data_[GetIndex(p)];
}

// ==============================
// BitmapCavas Implementation
// ==============================
template <typename T>
BitmapCanvas<T>::BitmapCanvas(Recti rect)
    : Bitmap<T>(rect.size)
    , pos(rect.pos)
{
}
template <typename T>
Recti BitmapCanvas<T>::GetRect() const
{
    return Rect(pos, this->dim_);
}
template <typename T>
Recti BitmapCanvas<T>::DrawLine(Vec2i a, Vec2i b, int thickness, T value)
{
    if (thickness == 1)
    {
        Vec2i ab  = b - a;
        int   w   = abs(ab.x);
        int   h   = abs(ab.y);
        int   dif = std::max(w, h);
        for (int i = 0; i <= dif; i++)
        {
            this->GetPixel(a + ab * i / dif) = value;
        }
        return Recti(std::min(a.x, b.x), std::min(a.y, b.y), w, h);
    }
}
template <typename T>
Recti BitmapCanvas<T>::DrawBox(Recti r, T value)
{
    for (int y = r.pos.y; y <= r.pos.y + r.size.y; y++)
    {
        Vec2i p(r.pos.x, y);
        std::fill_n(&this->GetPixel(p), r.size.x, value);
    }
    return r;
}

template <typename T>
void BitmapCanvas<T>::DrawBitmap(Vec2i p, const Bitmap<T>& bitmap)
{
	p = Clamp(p, Vec2i(0,0), this->GetDim());
	Vec2i dim = Clamp(p+bitmap.GetDim(), Vec2i(0, 0), this->GetDim())-p;
	for(int y = 0; y < dim.y; y++)
	{
		for(int x = 0; x < dim.x; x++)
		{
			Vec2i v(x,y);
			auto pixel = bitmap.GetPixel(v);
			if(pixel)
				this->GetPixel(v + p) = pixel;
		}
	}
}
