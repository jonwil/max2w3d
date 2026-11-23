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
#ifndef MATHCOORD3D_H
#define MATHCOORD3D_H

struct Coord2DBase;
class Coord2D;

struct __declspec(dllexport) Coord3DBase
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
			float x, y, z;
		};
		float v[3];
	};
};

class __declspec(dllexport) Coord3D : public Coord3DBase
{
public:
	Coord3D() {}
	Coord3D(const Coord3DBase &c3dIn) { x = c3dIn.x; y = c3dIn.y; z = c3dIn.z; }
	Coord3D(const Coord3D &c3dIn) { x = c3dIn.x; y = c3dIn.y; z = c3dIn.z; }
	explicit Coord3D(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
	explicit Coord3D(int iX, int iY, int iZ) { x = float(iX); y = float(iY); z = float(iZ); }
	explicit Coord3D(const Coord2D &c2dIn);
	explicit Coord3D(const Coord2DBase &c2dIn);
	~Coord3D() {}
	float GetLength() const;
	float GetLengthSqrd() const;
	float GetLengthEstimate() const;
	float GetLength2D() const;
	float GetLengthSqrd2D() const;
	float GetLengthEstimate2D() const;
	bool IsExactlyEqualTo(const Coord3D &c3dIn) const;
	Coord3D &operator =(const Coord3DBase &c3dIn);
	Coord3D &operator +=(const Coord3DBase &c3dIn);
	Coord3D &operator -=(const Coord3DBase &c3dIn);
	Coord3D &operator *=(float fScale);
	Coord3D &operator /=(float fVal);
	float operator *(const Coord3DBase &c3dIn) const;
	Coord3D &operator =(const Coord2DBase &c2dIn);
	Coord3D &operator =(const Coord2D &c2dIn);
	Coord3D &operator +=(const Coord2D &c2dIn);
	Coord3D &operator -=(const Coord2D &c2dIn);
	float operator *(const Coord2D &c2dIn) const;
	Coord3D &CrossProduct(const Coord3DBase &c3dInA, const Coord3DBase &c3dInB);
	Coord3D &Add(const Coord3DBase &c3dIn);
	Coord3D &Sub(const Coord3DBase &c3dIn);
	Coord3D &Scale(float fScale);
	Coord3D &Add(const Coord3DBase &c3dA, const Coord3DBase &c3dB);
	Coord3D &Sub(const Coord3DBase &c3dA, const Coord3DBase &c3dB);
	Coord3D &Scale(const Coord3DBase &c3dIn, float fScale);
	Coord3D &Negate();
	float Normalize();
	Coord3D &Add2D(const Coord3DBase &c3dIn);
	Coord3D &Sub2D(const Coord3DBase &c3dIn);
	Coord3D &Scale2D(float fScale);
	Coord3D &Add2D(const Coord3DBase &c3dA, const Coord3DBase &c3dB);
	Coord3D &Sub2D(const Coord3DBase &c3dA, const Coord3DBase &c3dB);
	Coord3D &Scale2D(const Coord3DBase &c3dIn, float fScale);
	float Normalize2D();
	Coord3D &Add(const Coord2D &c2dIn);
	Coord3D &Sub(const Coord2D &c2dIn);
	Coord3D &Add(const Coord2D &c2dA, const Coord3DBase &c3dB);
	Coord3D &Add(const Coord3DBase &c3dA, const Coord2D &c2dB);
	Coord3D &Sub(const Coord2D &c2dA, const Coord3DBase &c3dB);
	Coord3D &Sub(const Coord3DBase &c3dA, const Coord2D &c2dB);
	Coord3D &Set(float fX, float fY, float fZ);
	Coord3D &Set2D(float fX, float fY);
	Coord3D &SetXAxis();
	Coord3D &SetYAxis();
	Coord3D &SetZAxis();
	Coord3D &SetMinVect();
	Coord3D &SetMaxVect();
	Coord3D &SetZero();

	float length() const
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return (float)sqrt(x*x + y*y + z*z);
	}

	float lengthSqr() const
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return x*x + y*y + z*z;
	}

	float lengthEstimate() const
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return ((float)((((((((fabs(x))>(fabs(y)))? (fabs(x))+(fabs(y)/4) : (fabs(y))+(fabs(x)/4)))>(fabs(z)))? ((((fabs(x))>(fabs(y)))? (fabs(x))+(fabs(y)/4) : (fabs(y))+(fabs(x)/4)))+(fabs(z)/4) : (fabs(z))+((((fabs(x))>(fabs(y)))? (fabs(x))+(fabs(y)/4) : (fabs(y))+(fabs(x)/4))/4)))));
	}

	void normalize()
	{
		float len = length();

		if(len != 0.0f)
		{
			float OneOverLen = 1.0f / len;
			x *= OneOverLen;
			y *= OneOverLen;
			z *= OneOverLen;
		}
	}

	static void crossProduct(const Coord3D *a, const Coord3D *b, Coord3D *r)
	{
		DASSERT_MSG((*a).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((*b).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		r->x = (a->y * b->z - a->z * b->y);
		r->y = (a->z * b->x - a->x * b->z);
		r->z = (a->x * b->y - a->y * b->x);
	}

	void zero() { x = 0.0f; y = 0.0f; z = 0.0f; }

	void add(const Coord3DBase *a)
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((*a).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		x += a->x; y += a->y; z += a->z;
	}

	void sub(const Coord3DBase *a)
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((*a).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		x -= a->x; y -= a->y; z -= a->z;
	}

	void set(const Coord3DBase *a)
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		x = a->x; y = a->y; z = a->z;
	}

	void set(float ax, float ay, float az) { x = ax; y = ay; z = az; }

	void scale(float fScale)
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		x *= fScale; y *= fScale; z *= fScale;
	}

	bool equals(const Coord3DBase &r) const
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((r).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return x == r.x && y == r.y && z == r.z;
	}

	bool operator==(const Coord3D &r) const
	{
		DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		DASSERT_MSG((r).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
		return x == r.x && y == r.y && z == r.z;
	}
};

#include "mathcoord2d.h"

inline Coord3D::Coord3D(const Coord2D &c2dIn)
{
	x = c2dIn.x;
	y = c2dIn.y;
	z = 0.0f;
}

inline float Coord3D::GetLength() const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return sqrtf(sqr(x) + sqr(y) + sqr(z));
}

inline float Coord3D::GetLengthSqrd() const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return sqr(x) + sqr(y) + sqr(z);
}

inline float Coord3D::GetLengthEstimate(void) const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return ((float) ((((((((fabs(x))>(fabs(y)))? (fabs(x))+(fabs(y)/4) : (fabs(y))+(fabs(x)/4)))>(fabs(z)))? ((((fabs(x))>(fabs(y)))? (fabs(x))+(fabs(y)/4) : (fabs(y))+(fabs(x)/4)))+(fabs(z)/4) : (fabs(z))+((((fabs(x))>(fabs(y)))? (fabs(x))+(fabs(y)/4) : (fabs(y))+(fabs(x)/4))/4)))));
}

inline float Coord3D::GetLength2D() const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return sqrtf(sqr(x) + sqr(y));
}

inline float Coord3D::GetLengthSqrd2D() const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return sqr(x) + sqr(y);
}

inline float Coord3D::GetLengthEstimate2D(void) const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return ((float) (((((fabs(x))>(fabs(y)))? (fabs(x))+(fabs(y)/4) : (fabs(y))+(fabs(x)/4)))));
}

inline bool Coord3D::IsExactlyEqualTo(const Coord3D &c3dIn) const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c3dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return ((x == c3dIn.x) && (y == c3dIn.y) && (z == c3dIn.z));
}

inline Coord3D &Coord3D::operator =(const Coord3DBase &c3dIn)
{
	x = c3dIn.x;
	y = c3dIn.y;
	z = c3dIn.z;
	return *this;
}

inline Coord3D &Coord3D::operator +=(const Coord3DBase &c3dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c3dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x += c3dIn.x;
	y += c3dIn.y;
	z += c3dIn.z;
	return *this;
}

inline Coord3D &Coord3D::operator -=(const Coord3DBase &c3dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c3dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x -= c3dIn.x;
	y -= c3dIn.y;
	z -= c3dIn.z;
	return *this;
}

inline Coord3D &Coord3D::operator *=(float fScale)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x *= fScale;
	y *= fScale;
	z *= fScale;
	return *this;
}

inline Coord3D &Coord3D::operator /=(float fVal)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	float OneOverfVal = 1.0f / fVal;
	x *= OneOverfVal;
	y *= OneOverfVal;
	z *= OneOverfVal;
	return *this;
}

inline float Coord3D::operator *(const Coord3DBase &c3dIn) const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c3dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return (x * c3dIn.x) + (y * c3dIn.y) + (z * c3dIn.z);
}

inline Coord3D &Coord3D::operator =(const Coord2DBase &c2dIn)
{
	x = c2dIn.x;
	y = c2dIn.y;
	z = 0.0f;
	return *this;
}

inline Coord3D &Coord3D::operator =(const Coord2D &c2dIn)
{
	x = c2dIn.x;
	y = c2dIn.y;
	z = 0.0f;
	return *this;
}

inline Coord3D &Coord3D::operator +=(const Coord2D &c2dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c2dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x += c2dIn.x;
	y += c2dIn.y;
	return *this;
}

inline Coord3D &Coord3D::operator -=(const Coord2D &c2dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c2dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x -= c2dIn.x;
	y -= c2dIn.y;
	return *this;
}

inline float Coord3D::operator *(const Coord2D &c2dIn) const
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c2dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	return (x * c2dIn.x) + (y * c2dIn.y);
}

inline Coord3D &Coord3D::CrossProduct(const Coord3DBase &c3dInA, const Coord3DBase &c3dInB)
{
	DASSERT_MSG((c3dInA).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c3dInB).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = (c3dInA.y * c3dInB.z) - (c3dInA.z * c3dInB.y);
	y = (c3dInA.z * c3dInB.x) - (c3dInA.x * c3dInB.z);
	z = (c3dInA.x * c3dInB.y) - (c3dInA.y * c3dInB.x);
	return *this;
}

inline Coord3D &Coord3D::Add(const Coord3DBase &c3dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c3dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x += c3dIn.x;
	y += c3dIn.y;
	z += c3dIn.z;
	return *this;
}

inline Coord3D &Coord3D::Add(const Coord3DBase &c3dA, const Coord3DBase &c3dB)
{
	DASSERT_MSG((c3dA).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c3dB).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = c3dA.x + c3dB.x;
	y = c3dA.y + c3dB.y;
	z = c3dA.z + c3dB.z;
	return *this;
}

inline Coord3D &Coord3D::Sub(const Coord3DBase &c3dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c3dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x -= c3dIn.x;
	y -= c3dIn.y;
	z -= c3dIn.z;
	return *this;
}

inline Coord3D &Coord3D::Sub(const Coord3DBase &c3dA, const Coord3DBase &c3dB)
{
	DASSERT_MSG((c3dA).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c3dB).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = c3dA.x - c3dB.x;
	y = c3dA.y - c3dB.y;
	z = c3dA.z - c3dB.z;
	return *this;
}

inline Coord3D &Coord3D::Scale(float fScale)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x *= fScale;
	y *= fScale;
	z *= fScale;
	return *this;
}

inline Coord3D &Coord3D::Scale(const Coord3DBase &c3dIn, float fScale)
{
	DASSERT_MSG((c3dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = c3dIn.x * fScale;
	y = c3dIn.y * fScale;
	z = c3dIn.z * fScale;
	return *this;
}

inline Coord3D &Coord3D::Negate()
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = -x;
	y = -y;
	z = -z;
	return *this;
}

inline float Coord3D::Normalize()
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	float fLen = GetLength();
	float fOneOverfLen = 1.0f / fLen;
	x *= fOneOverfLen;
	y *= fOneOverfLen;
	z *= fOneOverfLen;
	return fLen;
}

inline Coord3D &Coord3D::Add2D(const Coord3DBase &c3dIn)
{
	DASSERT_MSG((Coord2D( *this )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((Coord2D( c3dIn )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x += c3dIn.x;
	y += c3dIn.y;
	return *this;
}

inline Coord3D &Coord3D::Add2D(const Coord3DBase &c3dA, const Coord3DBase &c3dB)
{
	DASSERT_MSG((Coord2D( c3dA )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((Coord2D( c3dB )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = c3dA.x + c3dB.x;
	y = c3dA.y + c3dB.y;
	return *this;
}

inline Coord3D &Coord3D::Sub2D(const Coord3DBase &c3dIn)
{
	DASSERT_MSG((Coord2D( *this )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((Coord2D( c3dIn )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x -= c3dIn.x;
	y -= c3dIn.y;
	return *this;
}

inline Coord3D &Coord3D::Sub2D(const Coord3DBase &c3dA, const Coord3DBase &c3dB)
{
	DASSERT_MSG((Coord2D( c3dA )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((Coord2D( c3dB )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = c3dA.x - c3dB.x;
	y = c3dA.y - c3dB.y;
	return *this;
}

inline Coord3D &Coord3D::Scale2D(float fScale)
{
	DASSERT_MSG((Coord2D( *this )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x *= fScale;
	y *= fScale;
	return *this;
}

inline Coord3D &Coord3D::Scale2D(const Coord3DBase &c3dIn, float fScale)
{
	DASSERT_MSG((Coord2D( *this )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((Coord2D( c3dIn )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = c3dIn.x * fScale;
	y = c3dIn.y * fScale;
	return *this;
}

inline float Coord3D::Normalize2D()
{
	DASSERT_MSG((Coord2D( *this )).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	float fLen = GetLength2D();
	float fOneOverfLen = 1.0f / fLen;
	x *= fOneOverfLen;
	y *= fOneOverfLen;
	return fLen;
}

inline Coord3D &Coord3D::Add(const Coord2D &c2dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c2dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x += c2dIn.x;
	y += c2dIn.y;
	return *this;
}

inline Coord3D &Coord3D::Sub(const Coord2D &c2dIn)
{
	DASSERT_MSG((*this).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c2dIn).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x -= c2dIn.x;
	y -= c2dIn.y;
	return *this;
}

inline Coord3D &Coord3D::Add(const Coord2D &c2dA, const Coord3DBase &c3dB)
{
	DASSERT_MSG((c2dA).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c3dB).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = c2dA.x + c3dB.x;
	y = c2dA.y + c3dB.y;
	z = 0.0f + c3dB.z;
	return *this;
}

inline Coord3D &Coord3D::Add(const Coord3DBase &c3dA, const Coord2D &c2dB)
{
	DASSERT_MSG((c3dA).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c2dB).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = c3dA.x + c2dB.x;
	y = c3dA.y + c2dB.y;
	z = c3dA.z + 0.0f;
	return *this;
}

inline Coord3D &Coord3D::Sub(const Coord2D &c2dA, const Coord3DBase &c3dB)
{
	DASSERT_MSG((c2dA).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c3dB).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = c2dA.x - c3dB.x;
	y = c2dA.y - c3dB.y;
	z = 0.0f - c3dB.z;
	return *this;
}

inline Coord3D &Coord3D::Sub(const Coord3DBase &c3dA, const Coord2D &c2dB)
{
	DASSERT_MSG((c3dA).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	DASSERT_MSG((c2dB).isInitialized(), "A math structure was used while uninitialized.  STOP!  Tell an engineer now.");
	x = c3dA.x - c2dB.x;
	y = c3dA.y - c2dB.y;
	z = c3dA.z - 0.0f;
	return *this;
}

inline Coord3D &Coord3D::Set(float fX, float fY, float fZ)
{
	x = fX;
	y = fY;
	z = fZ;
	return *this;
}

inline Coord3D &Coord3D::Set2D(float fX, float fY)
{
	x = fX;
	y = fY;
	return *this;
}

inline Coord3D &Coord3D::SetXAxis()
{
	x = 1.0f;
	y = 0.0f;
	z = 0.0f;
	return *this;
}

inline Coord3D &Coord3D::SetYAxis()
{
	x = 0.0f;
	y = 1.0f;
	z = 0.0f;
	return *this;
}

inline Coord3D &Coord3D::SetZAxis()
{
	x = 0.0f;
	y = 0.0f;
	z = 1.0f;
	return *this;
}

inline Coord3D &Coord3D::SetMinVect()
{
	x = y = z = -3.402823466e+38F;
	return *this;
}

inline Coord3D &Coord3D::SetMaxVect()
{
	x = y = z = 3.402823466e+38F;
	return *this;
}

inline Coord3D &Coord3D::SetZero()
{
	x = y = z = 0.0f;
	return *this;
}

inline Coord3D __declspec(dllexport) operator -(Coord3D arg)
{
	arg.Negate();
	return arg;
}

#endif
