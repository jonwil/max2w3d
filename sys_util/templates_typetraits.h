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
#ifndef TEMPLATES_TYPETRAITS_H
#define TEMPLATES_TYPETRAITS_H

namespace TypeTraits
{
	struct NoType
	{
		static bool const VALUE = false;
		char m;
	};

	struct YesType
	{
		static bool const VALUE = true;
		NoType m[ 2 ];
	};

	template <typename T> struct IsFundamentalBase
	{
		static bool const VALUE = false;
	};

	template <> struct IsFundamentalBase<void> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<bool> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<char> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<unsigned char> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<signed char> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<short> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<unsigned short> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<int> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<unsigned> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<long> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<unsigned long> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<long long> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<unsigned long long> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<float> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<double> { static bool const VALUE = true; };
	template <> struct IsFundamentalBase<long double> { static bool const VALUE = true; };

	template <typename T> struct IsIntegralBase
	{
		static bool const VALUE = false;
	};

	template <> struct IsIntegralBase<bool> { static bool const VALUE = true; };
	template <> struct IsIntegralBase<char> { static bool const VALUE = true; };
	template <> struct IsIntegralBase<unsigned char> { static bool const VALUE = true; };
	template <> struct IsIntegralBase<signed char> { static bool const VALUE = true; };
	template <> struct IsIntegralBase<short> { static bool const VALUE = true; };
	template <> struct IsIntegralBase<unsigned short> { static bool const VALUE = true; };
	template <> struct IsIntegralBase<int> { static bool const VALUE = true; };
	template <> struct IsIntegralBase<unsigned> { static bool const VALUE = true; };
	template <> struct IsIntegralBase<long> { static bool const VALUE = true; };
	template <> struct IsIntegralBase<unsigned long> { static bool const VALUE = true; };

	template <typename T> struct IsFloatingPointBase
	{
		static bool const VALUE = false;
	};

	template <> struct IsFloatingPointBase<float> { static bool const VALUE = true; };
	template <> struct IsFloatingPointBase<double> { static bool const VALUE = true; };
	template <> struct IsFloatingPointBase<long double> { static bool const VALUE = true; };
}

#endif
