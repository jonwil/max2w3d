/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
#ifndef MATH_H
#define MATH_H
#include "debug.h"
#include <math.h>

#ifndef PI
#define PI 3.14159265359f
#define TWO_PI 6.28318530718f
#endif

#undef min
#undef max

template <typename TYPE> const TYPE &min(const TYPE &x, const TYPE &y)
{
	return x < y ? x : y;
}

template <typename TYPE> const TYPE &max(const TYPE &x, const TYPE &y)
{
	return x > y ? x : y;
}

template <typename NUM> NUM sqr(NUM x)
{
	return x*x;
}

template <typename NUM> NUM clamp(NUM lo, NUM val, NUM hi)
{
	if (val < lo)
	{
		return lo;
	}
	else if (val > hi)
	{
		return hi;
	}
	else
	{
		return val;
	}
}

template <typename NUM> void expand(NUM &lo, NUM val, NUM &hi)
{
	if (val < lo)
	{
		lo = val;
		return;
	}

	if (val > hi)
	{
		hi = val;
	}
}

inline bool __declspec(dllexport) areApproxEqual(float num1, float num2, float epsilon)
{
	DASSERT(epsilon > 0.0f);
	float diff = num1 - num2;
	return diff < epsilon && diff > -epsilon;
}

inline float __declspec(dllexport) rad2deg(float fRadians) { return fRadians * (180/PI); }
inline float __declspec(dllexport) deg2rad(float fDegrees) { return fDegrees * (PI/180); }

#include "trig.h"
#include "mathcoord3d.h"
#include "mathcoord2d.h"
#include "mathmatrix4d.h"

struct __declspec(dllexport) RealRange
{
	float lo, hi;

	void combine(RealRange &other)
	{
		lo = ::min(lo, other.lo);
		hi = ::max(hi, other.hi);
	}

	RealRange() {}
	RealRange(float loParam, float hiParam) : lo(loParam), hi(hiParam) {}
};

struct __declspec(dllexport) IntRange
{
	int lo, hi;

	void combine(IntRange &other)
	{
		lo = ::min(lo, other.lo);
		hi = ::max(hi, other.hi);
	}

	IntRange() {}
	IntRange(int loParam, int hiParam) : lo(loParam), hi(hiParam) {}
};

struct __declspec(dllexport) Region2D
{
	Coord2D lo, hi;

	Region2D() {}
	explicit Region2D(const Coord2D &loParam, const Coord2D &hiParam) : lo(loParam), hi(hiParam) {}

	float width() const
	{
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return hi.x - lo.x;
	}
	float height() const
	{
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return hi.y - lo.y;
	}
	bool isInside(const Coord2D &point) const
	{
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((point).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return point.x > lo.x && point.x < hi.x && point.y > lo.y && point.y < hi.y;
	}
	bool lineSegmentIntersects(const Coord2D &startingPoint, const Coord2D &segment)
	{
		if(areApproxEqual(segment.x, 0.0f, (0.0001f)))
		{
			if(startingPoint.x < lo.x || startingPoint.x > hi.x)
			{
				return false;
			}
		}
		else
		{
			float a1 = (lo.x - startingPoint.x) / segment.x;
			float a2 = (hi.x - startingPoint.x) / segment.x;

			float t1 = ::min(a1, a2);
			float t2 = ::max(a1, a2);

			if(t1 > 1.0f || t2 < 0.0f)
			{
				return false;
			}
		}

		if (areApproxEqual(segment.y, 0.0f, (0.0001f)))
		{
			if(startingPoint.y < lo.y || startingPoint.y > hi.y)
			{
				return false;
			}
		}
		else
		{
			float a1 = (lo.y - startingPoint.y) / segment.y;
			float a2 = (hi.y - startingPoint.y) / segment.y;

			float t1 = ::min(a1, a2);
			float t2 = ::max(a1, a2);

			if (t1 > 1.0f || t2 < 0.0f)
			{
				return false;
			}
		}

		return true;
	}

	void expandBy(const Coord2D &c)
	{
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((c).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		expand(lo.x, c.x, hi.x);
		expand(lo.y, c.y, hi.y);
	}

	bool IsExactlyEqualTo(const Region2D &that) const
	{
		return that.lo.IsExactlyEqualTo(lo) && that.hi.IsExactlyEqualTo(hi);
	}
};

struct __declspec(dllexport) ICoord2DBase
{
#if defined(_DEBUG) || defined(_INTERNAL)
	bool isInitialized()
	{
		return true;
	}
#endif
	int x, y;
};

struct __declspec(dllexport) ICoord2D: public ICoord2DBase
{
	ICoord2D() {}
	ICoord2D(int x_, int y_) { x=x_; y=y_; }
	ICoord2D(const ICoord2DBase &rhs) { x=rhs.x; y=rhs.y; }
	ICoord2D &operator=(const ICoord2DBase &rhs) { x=rhs.x; y=rhs.y; return *this; }
	bool operator==(const ICoord2DBase &rhs) const
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((rhs).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return x==rhs.x&&y==rhs.y;
	}
	bool operator!=(const ICoord2DBase &rhs) const
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((rhs).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return x!=rhs.x||y!=rhs.y;
	}

	ICoord2D &operator+=(const ICoord2DBase &rhs)
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((rhs).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		x += rhs.x;
		y += rhs.y;
		return *this;
	}

	ICoord2D &operator-=(const ICoord2DBase &rhs)
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((rhs).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		x -= rhs.x;
		y -= rhs.y;
		return *this;
	}

	ICoord2D &operator*=(int rhs)
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		x *= rhs;
		y *= rhs;
		return *this;
	}

	ICoord2D &operator/=(int rhs)
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		x /= rhs;
		y /= rhs;
		return *this;
	}

	ICoord2D &MoveBy(int delta)
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		x+=delta;
		y+=delta;
		return *this;
	}
};

struct __declspec(dllexport) IRegion2D
{
	ICoord2DBase lo, hi;

	int width() const
	{
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return hi.x - lo.x;
	}
	int height() const
	{
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return hi.y - lo.y;
	}

	void expandBy(const ICoord2D &c)
	{
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((c).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		expand(lo.x, c.x, hi.x);
		expand(lo.y, c.y, hi.y);
	}

	bool operator==(const IRegion2D &rhs) const
	{
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return lo.x==rhs.lo.x&&lo.y==rhs.lo.y&&hi.x==rhs.hi.x&&hi.y==rhs.hi.y;
	}
	bool operator!=(const IRegion2D &rhs) const
	{
		return !operator==(rhs);
	}
};

struct __declspec(dllexport) ICoord3D
{
#if defined(_DEBUG) || defined(_INTERNAL)
	bool isInitialized()
	{
		return true;
	}
#endif

	int x, y, z;

	ICoord3D() {}
	ICoord3D(int x_, int y_, int z_): x(x_), y(y_), z(z_) {}

	int length() const
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return (int)sqrt((double)(x*x + y*y + z*z));
	}
	void zero()
	{
		x = 0;
		y = 0;
		z = 0;
	}
};

struct __declspec(dllexport) Region3D
{
	Coord3D lo, hi;

	float width() const
	{
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return hi.x - lo.x;
	}
	float height() const
	{
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return hi.y - lo.y;
	}
	float depth() const
	{
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return hi.z - lo.z;
	}

	void zero() { lo.zero(); hi.zero(); }
	bool isInRegionNoZ(const Coord3D *query) const
	{
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((Coord2D( *query )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return (lo.x < query->x) && (query->x < hi.x)
						&& (lo.y < query->y) && (query->y < hi.y);
	}
	bool isInRegionWithZ(const Coord3D *query) const
	{
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((Coord2D( *query )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return (lo.x < query->x) && (query->x < hi.x) && (lo.y < query->y) && (query->y < hi.y) && (lo.z < query->z) && (query->z < hi.z);
	}

	void expandBy(const Coord3D &c)
	{
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((c).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		expand(lo.x, c.x, hi.x);
		expand(lo.y, c.y, hi.y);
		expand(lo.z, c.z, hi.z);
	}
};

struct __declspec(dllexport) IRegion3D
{
	ICoord3D lo, hi;

	int width() const
	{
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return hi.x - lo.x;
	}
	int height() const
	{
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return hi.y - lo.y;
	}
	int depth() const
	{
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return hi.z - lo.z;
	}

	void expandBy(const ICoord3D &c)
	{
		DASSERT_MSG((hi).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((lo).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((c).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		expand(lo.x, c.x, hi.x);
		expand(lo.y, c.y, hi.y);
		expand(lo.z, c.z, hi.z);
	}
};

struct _declspec(dllexport) RGBColor
{
	float red, green, blue;

	RGBColor() {}
	explicit RGBColor(int c) { setFromInt(c); }
	RGBColor(float red_, float green_, float blue_) : red(red_), green(green_), blue(blue_) {}

	int getAsInt() const
	{
		return ((int)(red * 255.0) << 16) | ((int)(green * 255.0) << 8) | ((int)(blue * 255.0) << 0);
	}

	void setFromInt(int c)
	{
		red = ((c >> 16) & 0xff) / 255.0f;
		green = ((c >>  8) & 0xff) / 255.0f;
		blue = ((c >>  0) & 0xff) / 255.0f;
	}

};

inline bool __declspec(dllexport) operator==(RGBColor const &left, RGBColor const &right)
{
	return left.red == right.red && left.green == right.green && left.blue == right.blue;
}

inline bool __declspec(dllexport) operator!=(RGBColor const &left, RGBColor const &right)
{
	return !(left == right);
}

struct __declspec(dllexport) RGBAColorReal
{

	float red, green, blue, alpha;

};

typedef RGBAColorReal RGBAColor;

struct __declspec(dllexport) RGBAColorInt
{
	unsigned int red, green, blue, alpha;
};

#include "linesegment2d.h"
#include "basetypedebug.h"

#endif
