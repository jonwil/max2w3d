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
#ifndef MATHMATRIX4D_H
#define MATHMATRIX4D_H

class __declspec(dllexport) Matrix4D
{
public:
	Matrix4D() {};
	Matrix4D(const Matrix4D &m4dIn);
	__forceinline explicit Matrix4D(bool bIdentity);
	__forceinline explicit Matrix4D(const Coord3D &c3dAxis, float fAngle);
	__forceinline explicit Matrix4D(const Coord3D &c3dTranslate);
	__forceinline explicit Matrix4D(float fM11,float fM12,float fM13,float fM14,float fM21,float fM22,float fM23,float fM24,float fM31,float fM32,float fM33,float fM34,float fM41,float fM42,float fM43,float fM44);
	__forceinline Matrix4D &SetIdentity();
	__forceinline Matrix4D &Set(float fM11,float fM12,float fM13,float fM14,float fM21,float fM22,float fM23,float fM24,float fM31,float fM32,float fM33,float fM34,float fM41,float fM42,float fM43,float fM44);
	__forceinline Matrix4D &Set(const Coord3D &c3dAxis, float fAngle);
	__forceinline Matrix4D &Set(const Coord3D &c3dTranslate);
	__forceinline Coord3D &GetXVector(Coord3D &c3dXVect) const;
	__forceinline Coord3D &GetYVector(Coord3D &c3dXVect) const;
	__forceinline Coord3D &GetZVector(Coord3D &c3dXVect) const;
	__forceinline Coord3D &GetTranslationVector(Coord3D &c3dTranslation) const;
	__forceinline float Determinant() const;
	__forceinline Matrix4D &Transpose();
	__forceinline float Inverse();
	__forceinline Matrix4D &operator =(const Matrix4D &m4dIn);
	__forceinline Matrix4D &operator +=(const Matrix4D &m4dIn);
	__forceinline Matrix4D &operator -=(const Matrix4D &m4dIn);
	__forceinline Matrix4D &operator *=(const Matrix4D &B);
	__forceinline Matrix4D &operator *=(float d);
	__forceinline Matrix4D &operator /=(float d);
	__forceinline bool IsExactlyEqualTo(const Matrix4D &m4dIn);
	__forceinline Matrix4D &Multiply(const Matrix4D &m4dA, const Matrix4D &m4dB);
	__forceinline Coord3D &TransformCoord(const Coord3D &c3dIn, Coord3D &c3dOut);
	__forceinline Coord3D &RotateCoord(const Coord3D &c3dIn, Coord3D &c3dOut);

	union
	{
		struct
		{
			float m11, m12, m13, m14;
			float m21, m22, m23, m24;
			float m31, m32, m33, m34;
			float m41, m42, m43, m44;
		};
		float m[4][4];
	};
};

__forceinline Matrix4D::Matrix4D(bool bIdentity)
{
	if (bIdentity)
	{
		SetIdentity();
	}
}

__forceinline Matrix4D::Matrix4D(const Coord3D &c3dAxis, float fAngle)
{
	Set(c3dAxis, fAngle);
}

__forceinline Matrix4D::Matrix4D(const Matrix4D &m4dIn)
{
	*this = m4dIn;
}

__forceinline Matrix4D::Matrix4D(const Coord3D &c3dTranslate)
{
	Set(c3dTranslate);
}

__forceinline Matrix4D::Matrix4D(float fM11,float fM12,float fM13,float fM14,float fM21,float fM22,float fM23,float fM24,float fM31,float fM32,float fM33,float fM34,float fM41,float fM42,float fM43,float fM44)
{
	Set(fM11, fM12, fM13, fM14, fM21, fM22, fM23, fM24, fM31, fM32, fM33, fM34, fM41, fM42, fM43, fM44);
}

__forceinline Matrix4D &Matrix4D::SetIdentity()
{
	m11 = 1.0f; m12 = 0.0f; m13 = 0.0f; m14 = 0.0f;
	m21 = 0.0f; m22 = 1.0f; m23 = 0.0f; m24 = 0.0f;
	m31 = 0.0f; m32 = 0.0f; m33 = 1.0f; m34 = 0.0f;
	m41 = 0.0f; m42 = 0.0f; m43 = 0.0f; m44 = 1.0f;
	return *this;
}

__forceinline Matrix4D &Matrix4D::Set(float fM11,float fM12,float fM13,float fM14,float fM21,float fM22,float fM23,float fM24,float fM31,float fM32,float fM33,float fM34,float fM41,float fM42,float fM43,float fM44)
{
	m11 = fM11; m12 = fM12; m13 = fM13; m14 = fM14;
	m21 = fM21; m22 = fM22; m23 = fM23; m24 = fM24;
	m31 = fM31; m32 = fM32; m33 = fM33; m34 = fM34;
	m41 = fM41; m42 = fM42; m43 = fM43; m44 = fM44;
	return *this;
}

__forceinline Matrix4D &Matrix4D::Set(const Coord3D &c3dTranslate)
{
	SetIdentity();
	m14 = c3dTranslate.x;
	m24 = c3dTranslate.y;
	m34 = c3dTranslate.z;
	return *this;
}

__forceinline Matrix4D &Matrix4D::Set(const Coord3D &c3dAxis,float fAngle)
{
	DASSERT(fabsf(c3dAxis.GetLengthSqrd() - 1.0f) < 0.001f);
	float fSinTheta;
	float fCosTheta;

	__asm fld [fAngle];
	__asm fsincos;
	__asm fstp [fCosTheta];
	__asm fstp [fSinTheta];

	m11 = (c3dAxis.x * c3dAxis.x + fCosTheta * (1.0f - c3dAxis.x * c3dAxis.x));
	m12 = (c3dAxis.x * c3dAxis.y * (1.0f - fCosTheta) - c3dAxis.z * fSinTheta);
	m13 = (c3dAxis.z * c3dAxis.x * (1.0f - fCosTheta) + c3dAxis.y * fSinTheta);
	m14 = 0.0f;
	m21 = (c3dAxis.x * c3dAxis.y * (1.0f - fCosTheta) + c3dAxis.z * fSinTheta);
	m22 = (c3dAxis.y * c3dAxis.y + fCosTheta * (1.0f - c3dAxis.y * c3dAxis.y));
	m23 = (c3dAxis.y * c3dAxis.z * (1.0f - fCosTheta) - c3dAxis.x * fSinTheta);
	m24 = 0.0;
	m31 = (c3dAxis.z * c3dAxis.x * (1.0f - fCosTheta) - c3dAxis.y * fSinTheta);
	m32 = (c3dAxis.y * c3dAxis.z * (1.0f - fCosTheta) + c3dAxis.x * fSinTheta);
	m33 = (c3dAxis.z * c3dAxis.z + fCosTheta * (1 - c3dAxis.z * c3dAxis.z));
	m34 = 0.0;
	m41 = 0.0f;
	m42 = 0.0f;
	m43 = 0.0f;
	m44 = 1.0f;
	return *this;
}

__forceinline Matrix4D &Matrix4D::Transpose()
{
	{*(unsigned int *)&m12 ^= *(unsigned int *)&m21;*(unsigned int *)&m21 ^= *(unsigned int *)&m12;*(unsigned int *)&m12 ^= *(unsigned int *)&m21;};
	{*(unsigned int *)&m13 ^= *(unsigned int *)&m31;*(unsigned int *)&m31 ^= *(unsigned int *)&m13;*(unsigned int *)&m13 ^= *(unsigned int *)&m31;};
	{*(unsigned int *)&m14 ^= *(unsigned int *)&m41;*(unsigned int *)&m41 ^= *(unsigned int *)&m14;*(unsigned int *)&m14 ^= *(unsigned int *)&m41;};
	{*(unsigned int *)&m23 ^= *(unsigned int *)&m32;*(unsigned int *)&m32 ^= *(unsigned int *)&m23;*(unsigned int *)&m23 ^= *(unsigned int *)&m32;};
	{*(unsigned int *)&m24 ^= *(unsigned int *)&m42;*(unsigned int *)&m42 ^= *(unsigned int *)&m24;*(unsigned int *)&m24 ^= *(unsigned int *)&m42;};
	{*(unsigned int *)&m43 ^= *(unsigned int *)&m34;*(unsigned int *)&m34 ^= *(unsigned int *)&m43;*(unsigned int *)&m43 ^= *(unsigned int *)&m34;};
	return *this;
}

__forceinline float Matrix4D::Determinant() const
{
	float fA0 = m[0][0]*m[1][1] - m[0][1]*m[1][0];
	float fA1 = m[0][0]*m[1][2] - m[0][2]*m[1][0];
	float fA2 = m[0][0]*m[1][3] - m[0][3]*m[1][0];
	float fA3 = m[0][1]*m[1][2] - m[0][2]*m[1][1];
	float fA4 = m[0][1]*m[1][3] - m[0][3]*m[1][1];
	float fA5 = m[0][2]*m[1][3] - m[0][3]*m[1][2];
	float fB0 = m[2][0]*m[3][1] - m[2][1]*m[3][0];
	float fB1 = m[2][0]*m[3][2] - m[2][2]*m[3][0];
	float fB2 = m[2][0]*m[3][3] - m[2][3]*m[3][0];
	float fB3 = m[2][1]*m[3][2] - m[2][2]*m[3][1];
	float fB4 = m[2][1]*m[3][3] - m[2][3]*m[3][1];
	float fB5 = m[2][2]*m[3][3] - m[2][3]*m[3][2];

	float fDet = fA0*fB5 - fA1*fB4 + fA2*fB3 + fA3*fB2 - fA4*fB1 + fA5*fB0;
	return fDet;
}

__forceinline float Matrix4D::Inverse()
{
	float fA0 = m[0][0]*m[1][1] - m[0][1]*m[1][0];
	float fA1 = m[0][0]*m[1][2] - m[0][2]*m[1][0];
	float fA2 = m[0][0]*m[1][3] - m[0][3]*m[1][0];
	float fA3 = m[0][1]*m[1][2] - m[0][2]*m[1][1];
	float fA4 = m[0][1]*m[1][3] - m[0][3]*m[1][1];
	float fA5 = m[0][2]*m[1][3] - m[0][3]*m[1][2];
	float fB0 = m[2][0]*m[3][1] - m[2][1]*m[3][0];
	float fB1 = m[2][0]*m[3][2] - m[2][2]*m[3][0];
	float fB2 = m[2][0]*m[3][3] - m[2][3]*m[3][0];
	float fB3 = m[2][1]*m[3][2] - m[2][2]*m[3][1];
	float fB4 = m[2][1]*m[3][3] - m[2][3]*m[3][1];
	float fB5 = m[2][2]*m[3][3] - m[2][3]*m[3][2];

	float fDet = fA0*fB5 - fA1*fB4 + fA2*fB3 + fA3*fB2 - fA4*fB1 + fA5*fB0;

	if (fabsf(fDet) <= (0.0001f))
	{
		return 0.0f;
	}

	Matrix4D m4dInverse;

	m4dInverse.m[0][0] = +(m[1][1]*fB5 - m[1][2]*fB4 + m[1][3]*fB3);
	m4dInverse.m[1][0] = -(m[1][0]*fB5 + m[1][2]*fB2 - m[1][3]*fB1);
	m4dInverse.m[2][0] = +(m[1][0]*fB4 - m[1][1]*fB2 + m[1][3]*fB0);
	m4dInverse.m[3][0] = -(m[1][0]*fB3 + m[1][1]*fB1 - m[1][2]*fB0);
	m4dInverse.m[0][1] = -(m[0][1]*fB5 + m[0][2]*fB4 - m[0][3]*fB3);
	m4dInverse.m[1][1] = +(m[0][0]*fB5 - m[0][2]*fB2 + m[0][3]*fB1);
	m4dInverse.m[2][1] = -(m[0][0]*fB4 + m[0][1]*fB2 - m[0][3]*fB0);
	m4dInverse.m[3][1] = +(m[0][0]*fB3 - m[0][1]*fB1 + m[0][2]*fB0);
	m4dInverse.m[0][2] = +(m[3][1]*fA5 - m[3][2]*fA4 + m[3][3]*fA3);
	m4dInverse.m[1][2] = -(m[3][0]*fA5 + m[3][2]*fA2 - m[3][3]*fA1);
	m4dInverse.m[2][2] = +(m[3][0]*fA4 - m[3][1]*fA2 + m[3][3]*fA0);
	m4dInverse.m[3][2] = -(m[3][0]*fA3 + m[3][1]*fA1 - m[3][2]*fA0);
	m4dInverse.m[0][3] = -(m[2][1]*fA5 + m[2][2]*fA4 - m[2][3]*fA3);
	m4dInverse.m[1][3] = +(m[2][0]*fA5 - m[2][2]*fA2 + m[2][3]*fA1);
	m4dInverse.m[2][3] = -(m[2][0]*fA4 + m[2][1]*fA2 - m[2][3]*fA0);
	m4dInverse.m[3][3] = +(m[2][0]*fA3 - m[2][1]*fA1 + m[2][2]*fA0);

	float fOneOverDet = ((float)1.0) / fDet;

	m4dInverse *= fOneOverDet;
	*this = m4dInverse;

	return fDet;
}

__forceinline Matrix4D &Matrix4D::operator =(const Matrix4D &m4dIn)
{
	if(this != &m4dIn)
	{
		m11 = m4dIn.m11; m12 = m4dIn.m12; m13 = m4dIn.m13; m14 = m4dIn.m14;
		m21 = m4dIn.m21; m22 = m4dIn.m22; m23 = m4dIn.m23; m24 = m4dIn.m24;
		m31 = m4dIn.m31; m32 = m4dIn.m32; m33 = m4dIn.m33; m34 = m4dIn.m34;
		m41 = m4dIn.m41; m42 = m4dIn.m42; m43 = m4dIn.m43; m44 = m4dIn.m44;
	}
	return *this;
}

__forceinline Matrix4D &Matrix4D::operator +=(const Matrix4D &m4dIn)
{
	m11 += m4dIn.m11; m12 += m4dIn.m12; m13 += m4dIn.m13; m14 += m4dIn.m14;
	m21 += m4dIn.m21; m22 += m4dIn.m22; m23 += m4dIn.m23; m24 += m4dIn.m24;
	m31 += m4dIn.m31; m32 += m4dIn.m32; m33 += m4dIn.m33; m34 += m4dIn.m34;
	m41 += m4dIn.m41; m42 += m4dIn.m42; m43 += m4dIn.m43; m44 += m4dIn.m44;
	return *this;
}

__forceinline Matrix4D &Matrix4D::operator -=(const Matrix4D &m4dIn)
{
	m11 -= m4dIn.m11; m12 -= m4dIn.m12; m13 -= m4dIn.m13; m14 -= m4dIn.m14;
	m21 -= m4dIn.m21; m22 -= m4dIn.m22; m23 -= m4dIn.m23; m24 -= m4dIn.m24;
	m31 -= m4dIn.m31; m32 -= m4dIn.m32; m33 -= m4dIn.m33; m34 -= m4dIn.m34;
	m41 -= m4dIn.m41; m42 -= m4dIn.m42; m43 -= m4dIn.m43; m44 -= m4dIn.m44;
	return *this;
}

__forceinline Matrix4D &Matrix4D::operator *=(float fScale)
{
	m11 *= fScale; m12 *= fScale; m13 *= fScale; m14 *= fScale;
	m21 *= fScale; m22 *= fScale; m23 *= fScale; m24 *= fScale;
	m31 *= fScale; m32 *= fScale; m33 *= fScale; m34 *= fScale;
	m41 *= fScale; m42 *= fScale; m43 *= fScale; m44 *= fScale;
	return *this;
}

__forceinline Matrix4D &Matrix4D::operator /=(float fDivisor)
{
	float fOneOverDiv = 1.0f / fDivisor;

	m11 *= fOneOverDiv; m12 *= fOneOverDiv; m13 *= fOneOverDiv; m14 *= fOneOverDiv;
	m21 *= fOneOverDiv; m22 *= fOneOverDiv; m23 *= fOneOverDiv; m24 *= fOneOverDiv;
	m31 *= fOneOverDiv; m32 *= fOneOverDiv; m33 *= fOneOverDiv; m34 *= fOneOverDiv;
	m41 *= fOneOverDiv; m42 *= fOneOverDiv; m43 *= fOneOverDiv; m44 *= fOneOverDiv;
	return *this;
}

__forceinline Coord3D &Matrix4D::TransformCoord(const Coord3D &c3dIn, Coord3D &c3dOut)
{
	float x,y,z;
	x = (m11 * c3dIn.x) + (m12 * c3dIn.y) + (m13 * c3dIn.z) + m14;
	y = (m21 * c3dIn.x) + (m22 * c3dIn.y) + (m23 * c3dIn.z) + m24;
	z = (m31 * c3dIn.x) + (m32 * c3dIn.y) + (m33 * c3dIn.z) + m34;

	return c3dOut.Set(x,y,z);
}

__forceinline Coord3D &Matrix4D::RotateCoord(const Coord3D &c3dIn, Coord3D &c3dOut)
{
	float x,y,z;
	x = (m11 * c3dIn.x) + (m12 * c3dIn.y) + (m13 * c3dIn.z);
	y = (m21 * c3dIn.x) + (m22 * c3dIn.y) + (m23 * c3dIn.z);
	z = (m31 * c3dIn.x) + (m32 * c3dIn.y) + (m33 * c3dIn.z);

	return c3dOut.Set(x,y,z);
}

__forceinline Matrix4D &Matrix4D::Multiply(const Matrix4D &m4dA, const Matrix4D &m4dB)
{
	m11 = m4dA.m11*m4dB.m11 + m4dA.m12*m4dB.m21 + m4dA.m13*m4dB.m31 + m4dA.m14*m4dB.m41;
	m12 = m4dA.m11*m4dB.m12 + m4dA.m12*m4dB.m22 + m4dA.m13*m4dB.m32 + m4dA.m14*m4dB.m42;
	m13 = m4dA.m11*m4dB.m13 + m4dA.m12*m4dB.m23 + m4dA.m13*m4dB.m33 + m4dA.m14*m4dB.m43;
	m14 = m4dA.m11*m4dB.m14 + m4dA.m12*m4dB.m24 + m4dA.m13*m4dB.m34 + m4dA.m14*m4dB.m44;

	m21 = m4dA.m21*m4dB.m11 + m4dA.m22*m4dB.m21 + m4dA.m23*m4dB.m31 + m4dA.m24*m4dB.m41;
	m22 = m4dA.m21*m4dB.m12 + m4dA.m22*m4dB.m22 + m4dA.m23*m4dB.m32 + m4dA.m24*m4dB.m42;
	m23 = m4dA.m21*m4dB.m13 + m4dA.m22*m4dB.m23 + m4dA.m23*m4dB.m33 + m4dA.m24*m4dB.m43;
	m24 = m4dA.m21*m4dB.m14 + m4dA.m22*m4dB.m24 + m4dA.m23*m4dB.m34 + m4dA.m24*m4dB.m44;

	m31 = m4dA.m31*m4dB.m11 + m4dA.m32*m4dB.m21 + m4dA.m33*m4dB.m31 + m4dA.m34*m4dB.m41;
	m32 = m4dA.m31*m4dB.m12 + m4dA.m32*m4dB.m22 + m4dA.m33*m4dB.m32 + m4dA.m34*m4dB.m42;
	m33 = m4dA.m31*m4dB.m13 + m4dA.m32*m4dB.m23 + m4dA.m33*m4dB.m33 + m4dA.m34*m4dB.m43;
	m34 = m4dA.m31*m4dB.m14 + m4dA.m32*m4dB.m24 + m4dA.m33*m4dB.m34 + m4dA.m34*m4dB.m44;

	m41 = m4dA.m41*m4dB.m11 + m4dA.m42*m4dB.m21 + m4dA.m43*m4dB.m31 + m4dA.m44*m4dB.m41;
	m42 = m4dA.m41*m4dB.m12 + m4dA.m42*m4dB.m22 + m4dA.m43*m4dB.m32 + m4dA.m44*m4dB.m42;
	m43 = m4dA.m41*m4dB.m13 + m4dA.m42*m4dB.m23 + m4dA.m43*m4dB.m33 + m4dA.m44*m4dB.m43;
	m44 = m4dA.m41*m4dB.m14 + m4dA.m42*m4dB.m24 + m4dA.m43*m4dB.m34 + m4dA.m44*m4dB.m44;
	return *this;
}

__forceinline bool Matrix4D::IsExactlyEqualTo(const Matrix4D &m4dIn)
{
	if(this == &m4dIn)
	{
		return true;
	}
	unsigned int * puA = (unsigned int *)&m;
	unsigned int * puB = (unsigned int *)&m4dIn.m;
	unsigned int uResult = 0;

	for(int i = 0; i < 4; ++i)
	{
		uResult |= *puA++ ^ *puB++;
		uResult |= *puA++ ^ *puB++;
		uResult |= *puA++ ^ *puB++;
		uResult |= *puA++ ^ *puB++;

		if(uResult)
		{
			return false;
		}
	}
	return true;
}

__forceinline Coord3D &Matrix4D::GetXVector(Coord3D &c3dXVect) const
{
	c3dXVect.x = m[0][0];
	c3dXVect.y = m[1][0];
	c3dXVect.z = m[2][0];
	return c3dXVect;
}

__forceinline Coord3D &Matrix4D::GetYVector(Coord3D &c3dYVect) const
{
	c3dYVect.x = m[0][1];
	c3dYVect.y = m[1][1];
	c3dYVect.z = m[2][1];
	return c3dYVect;
}

__forceinline Coord3D &Matrix4D::GetZVector(Coord3D &c3dZVect) const
{
	c3dZVect.x = m[0][2];
	c3dZVect.y = m[1][2];
	c3dZVect.z = m[2][2];
	return c3dZVect;
}

__forceinline Coord3D &Matrix4D::GetTranslationVector(Coord3D &c3dTranslation) const
{
	c3dTranslation.x = m[0][3];
	c3dTranslation.y = m[1][3];
	c3dTranslation.z = m[2][3];
	return c3dTranslation;
}

#endif
