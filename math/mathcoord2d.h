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
#ifndef MATHCOORD2D_H
#define MATHCOORD2D_H

struct __declspec(dllexport) Coord2DBase
{
#if defined(_DEBUG) || defined(_INTERNAL)
	bool isInitialized()
	{
		return true;
	}
#endif

	union
	{
		struct
		{
			float x, y;
		};
		float v[2];
	};
};

class Coord3D;

class __declspec(dllexport) Coord2D : public Coord2DBase
{
public:
	Coord2D() {}
	explicit Coord2D(const Coord2DBase &c2dIn) { x = c2dIn.x; y = c2dIn.y; }
	Coord2D(const Coord2D &c2dIn) { x = c2dIn.x; y = c2dIn.y; }
	explicit Coord2D(float fX, float fY) { x = fX; y = fY; }
	explicit Coord2D(int iX, int iY) { x = float(iX); y = float(iY); }
	explicit Coord2D(const Coord3DBase &c3dIn);
	~Coord2D() {}
	float GetLength() const;
	float GetLengthSqrd() const;
	float GetLengthEstimate() const;
	bool IsExactlyEqualTo(const Coord2D &c2dIn) const;
	Coord2D &operator =(const Coord2DBase &c2dIn);
	Coord2D &operator +=(const Coord2D &c2dIn);
	Coord2D &operator -=(const Coord2D &c2dIn);
	Coord2D &operator *=(float fScale);
	Coord2D &operator /=(float fVal);
	float operator *(const Coord2D &c2dIn) const;
	Coord2D &Add(const Coord2D &c2dIn);
	Coord2D &Sub(const Coord2D &c2dIn);
	Coord2D &operator =(const Coord3DBase &c3dIn);
	Coord2D &operator +=(const Coord3DBase &c3dIn);
	Coord2D &operator -=(const Coord3DBase &c3dIn);
	float operator *(const Coord3DBase &c3dIn) const;
	Coord2D &Add(const Coord3DBase &c3dIn);
	Coord2D &Sub(const Coord3DBase &c3dIn);
	Coord2D &Scale(float fScale);
	Coord2D &Negate();
	Coord2D &Set(float fX, float fY);
	float Normalize();
	Coord2D &Rotate(float fAngle);
	Coord2D &Rotate(float fSinAngle, float fCosAngle);
	Coord2D &Rotate(const Coord2D &c2dIn, float fAngle);
	Coord2D &Rotate(Coord2D &c2dIn, float fSinAngle, float fCosAngle);
	Coord2D &SetXAxis();
	Coord2D &SetYAxis();
	Coord2D &SetMinVect();
	Coord2D &SetMaxVect();
	Coord2D &SetZero();

	float length() const
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return sqrtf(x*x + y*y);
	}

	void normalize(void)
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		float len = length();

		if(len != 0)
		{
			x /= len;
			y /= len;
		}
	}

	float toAngle(void) const
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		const float len = length();

		if(len == 0.0f)
		{
			return 0.0f;
		}

		float c = clamp<float>(-1.0f, x/len, 1.0f);
		return y < 0.0f ? -ACos(c) : ACos(c);
	}
};

#include "mathcoord3d.h"

__forceinline float Coord2D::GetLength() const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return sqrtf(sqr(x) + sqr(y));
}

__forceinline float Coord2D::GetLengthSqrd() const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return sqr(x) + sqr(y);
}

__forceinline float Coord2D::GetLengthEstimate(void) const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return ((float)(((((fabs(x))>(fabs(y)))?(fabs(x))+(fabs(y)/4) :(fabs(y))+(fabs(x)/4)))));
}

__forceinline bool Coord2D::IsExactlyEqualTo(const Coord2D &c2dIn) const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c2dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return (x == c2dIn.x) && (y == c2dIn.y);
}

__forceinline Coord2D &Coord2D::operator =(const Coord2DBase &c2dIn)
{
	x = c2dIn.x;
	y = c2dIn.y;
	return *this;
}

__forceinline Coord2D &Coord2D::operator +=(const Coord2D &c2dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c2dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x += c2dIn.x;
	y += c2dIn.y;
	return *this;
}

__forceinline Coord2D &Coord2D::operator -=(const Coord2D &c2dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c2dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x -= c2dIn.x;
	y -= c2dIn.y;
	return *this;
}

__forceinline Coord2D &Coord2D::operator *=(float fScale)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x *= fScale;
	y *= fScale;
	return *this;
}

__forceinline Coord2D &Coord2D::operator /=(float fVal)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	float OneOverfVal = 1.0f / fVal;
	x *= OneOverfVal;
	y *= OneOverfVal;
	return *this;
}

__forceinline float Coord2D::operator *(const Coord2D &c2dIn) const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c2dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return (x * c2dIn.x) + (y * c2dIn.y);
}

__forceinline Coord2D &Coord2D::Add(const Coord2D &c2dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c2dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x += c2dIn.x;
	y += c2dIn.y;
	return *this;
}

__forceinline Coord2D &Coord2D::Sub(const Coord2D &c2dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c2dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x -= c2dIn.x;
	y -= c2dIn.y;
	return *this;
}

__forceinline Coord2D::Coord2D(const Coord3DBase &c3dIn)
{
	x = c3dIn.x;
	y = c3dIn.y;
}

__forceinline Coord2D &Coord2D::operator =(const Coord3DBase &c3dIn)
{
	DASSERT_MSG((Coord2D( c3dIn )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = c3dIn.x;
	y = c3dIn.y;
	return *this;
}

__forceinline Coord2D &Coord2D::operator +=(const Coord3DBase &c3dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((Coord2D( c3dIn )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x += c3dIn.x;
	y += c3dIn.y;
	return *this;
}

__forceinline Coord2D &Coord2D::operator -=(const Coord3DBase &c3dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((Coord2D( c3dIn )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x -= c3dIn.x;
	y -= c3dIn.y;
	return *this;
}

__forceinline float Coord2D::operator *(const Coord3DBase &c3dIn) const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((Coord2D( c3dIn )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return (x * c3dIn.x) + (y * c3dIn.y);
}

__forceinline Coord2D &Coord2D::Add(const Coord3DBase &c3dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((Coord2D( c3dIn )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x += c3dIn.x;
	y += c3dIn.y;
	return *this;
}

__forceinline Coord2D &Coord2D::Sub(const Coord3DBase &c3dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((Coord2D( c3dIn )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x -= c3dIn.x;
	y -= c3dIn.y;
	return *this;
}

__forceinline Coord2D &Coord2D::Scale(float fScale)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x *= fScale;
	y *= fScale;
	return *this;
}

__forceinline Coord2D &Coord2D::Negate()
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = -x;
	y = -y;
	return *this;
}

__forceinline Coord2D &Coord2D::Set(float fX, float fY)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = fX;
	y = fY;
	return *this;
}

__forceinline float Coord2D::Normalize()
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	float fLen = GetLength();
	float fOneOverfLen = 1.0f / fLen;
	x *= fOneOverfLen;
	y *= fOneOverfLen;
	return fLen;
}

__forceinline Coord2D &Coord2D::Rotate(float fAngle)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	float fSinAngle = sinf(fAngle);
	float fCosAngle = cosf(fAngle);

	__asm fld [fAngle];
	__asm fsincos;
	__asm fstp [fCosAngle];
	__asm fstp [fSinAngle];

	float fTemp;
	fTemp = x * fCosAngle - y * fSinAngle;
	y = x * fSinAngle + y * fCosAngle;
	x = fTemp;
	return *this;
}

__forceinline Coord2D &Coord2D::Rotate(float fSinAngle, float fCosAngle)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	float fTemp;
	fTemp = x * fCosAngle - y * fSinAngle;
	y = x * fSinAngle + y * fCosAngle;
	x = fTemp;
	return *this;
}

__forceinline Coord2D &Coord2D::Rotate(const Coord2D &c2dIn, float fAngle)
{
	DASSERT_MSG((c2dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT(this != &c2dIn);
	float fSinAngle;
	float fCosAngle;

	__asm fld [fAngle];
	__asm fsincos;
	__asm fstp [fCosAngle];
	__asm fstp [fSinAngle];

	x = c2dIn.x * fCosAngle - c2dIn.y * fSinAngle;
	y = c2dIn.x * fSinAngle + c2dIn.y * fCosAngle;
	return *this;
}

__forceinline Coord2D &Coord2D::Rotate(Coord2D &c2dIn, float fSinAngle, float fCosAngle)
{
	DASSERT_MSG((c2dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT(this != &c2dIn);
	x = c2dIn.x * fCosAngle - c2dIn.y * fSinAngle;
	y = c2dIn.x * fSinAngle + c2dIn.y * fCosAngle;
	return *this;
}

__forceinline Coord2D &Coord2D::SetXAxis()
{
	x = 1.0f;
	y = 0.0f;
	return *this;
}

__forceinline Coord2D &Coord2D::SetYAxis()
{
	x = 0.0f;
	y = 1.0f;
	return *this;
}

__forceinline Coord2D &Coord2D::SetMinVect()
{
	x = y = -3.402823466e+38F;
	return *this;
}

__forceinline Coord2D &Coord2D::SetMaxVect()
{
	x = y = 3.402823466e+38F;
	return *this;
}

__forceinline Coord2D &Coord2D::SetZero()
{
	x = y = 0.0f;
	return *this;
}

#endif
