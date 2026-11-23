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
#ifndef UNICODESTRING_H
#define UNICODESTRING_H
#include "stringbase.h"

class AsciiString;

class __declspec(dllexport) UnicodeString : public StringBase<wchar_t>
{
public:
	static const UnicodeString TheEmptyString;
	UnicodeString() {}
	UnicodeString(const UnicodeString &stringSrc) : StringBase<wchar_t>(stringSrc) {}
	UnicodeString(const wchar_t *s) : StringBase<wchar_t>(s) {}
	UnicodeString(const wchar_t *s, int len) : StringBase<wchar_t>(s, len) {}
	explicit UnicodeString(wchar_t c) : StringBase<wchar_t>(c) {}
	UnicodeString(const UnicodeString &stringSrc, int pos, int len) : StringBase<wchar_t>(stringSrc, pos, len) {}
	explicit UnicodeString(const AsciiString &stringSrc); 
	void format(const UnicodeString *format, ...);
	void format(const wchar_t *format, ...);
	void translate(const AsciiString &stringSrc);
	void translate(const char *stringSrc);
	UnicodeString &operator=(const UnicodeString &s) { set(s); return *this; }
	UnicodeString &operator=(const wchar_t *s) { set(s); return *this; }
	UnicodeString &operator=(wchar_t c) { set(c); return *this; }
	UnicodeString &operator+=(const UnicodeString &s) { concat(s); return *this; }
	UnicodeString &operator+=(const wchar_t *s) { concat(s); return *this; }
	UnicodeString &operator+=(wchar_t c) { concat(c); return *this; }
};

inline bool operator<( const UnicodeString &lhs, const UnicodeString &rhs )
{
	return lhs.compare(rhs) < 0;
}
inline bool operator<(const UnicodeString &lhs, const wchar_t *rhs)
{
	return lhs.compare(rhs) < 0;
}
inline bool operator<(const wchar_t *lhs, const UnicodeString &rhs)
{
	return rhs.compare(lhs) > 0;
}
inline bool operator>( const UnicodeString &lhs, const UnicodeString &rhs )
{
	return lhs.compare(rhs) > 0;
}
inline bool operator>(const UnicodeString &lhs, const wchar_t *rhs)
{
	return lhs.compare(rhs) > 0;
}
inline bool operator>(const wchar_t *lhs, const UnicodeString &rhs)
{
	return rhs.compare(lhs) < 0;
}

inline bool operator==( const UnicodeString &lhs, const UnicodeString &rhs )
{
	return lhs.compare(rhs) == 0;
}
inline bool operator==( const UnicodeString &lhs, const wchar_t *rhs )
{
	return lhs.compare(rhs) == 0;
}
inline bool operator==( const wchar_t *lhs, const UnicodeString &rhs )
{
	return rhs.compare(lhs) == 0;
}

inline bool operator!=( const UnicodeString &lhs, const UnicodeString &rhs )
{
	return lhs.compare(rhs) != 0;
}
inline bool operator!=( const UnicodeString &lhs, const wchar_t *rhs )
{
	return lhs.compare(rhs) != 0;
}
inline bool operator!=( const wchar_t *lhs, const UnicodeString &rhs )
{
	return rhs.compare(lhs) != 0;
}
#endif
