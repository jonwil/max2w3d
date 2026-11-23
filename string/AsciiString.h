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
#ifndef ASCIISTRING_H
#define ASCIISTRING_H
#include "stringbase.h"

class UnicodeString;
class PooledString;

class __declspec(dllexport) AsciiString : public StringBase<char>
{
public:
	static AsciiString const TheEmptyString;
	AsciiString() {}
	AsciiString(const AsciiString &stringSrc) : StringBase<char>(stringSrc) {}
	explicit AsciiString(const UnicodeString &stringSrc); 
	AsciiString(const char *s) : StringBase<char>(s) {}
	AsciiString(const char *s, int len) : StringBase<char>(s, len) {}
	explicit AsciiString(char c) : StringBase<char>(c) {}
	AsciiString(const AsciiString &stringSrc, int pos, int len) : StringBase<char>(stringSrc, pos, len) {}
	AsciiString(const char *s, int pos, int len) : StringBase<char>(s, pos, len) {}
	void format(const AsciiString *formatIn, ...);
	void format(const char* s, ...);
	void translate(const UnicodeString& stringSrc);
	void translate(const wchar_t *stringSrc);
	AsciiString &operator=(const AsciiString &s) { set(s); return *this; }
	AsciiString &operator=(const char *s) { set(s); return *this; }
	AsciiString &operator=(char c) { set(c); return *this; }
	AsciiString &operator=(const UnicodeString& s);
	AsciiString &operator+=(const AsciiString &str) { concat(str); return *this; }
    AsciiString &operator+=(const PooledString &str);
	AsciiString &operator+=(const char *s) { concat(s); return *this; }
	AsciiString &operator+=(char c) { concat(c); return *this; }
};

inline bool operator<( const AsciiString &lhs, const AsciiString &rhs )
{
	return lhs.compare(rhs) < 0;
}
inline bool operator<(const AsciiString &lhs, const char *rhs)
{
	return lhs.compare(rhs) < 0;
}
inline bool operator<(const char *lhs, const AsciiString &rhs)
{
	return rhs.compare(lhs) > 0;
}

inline bool operator>( const AsciiString &lhs, const AsciiString &rhs )
{
	return lhs.compare(rhs) > 0;
}
inline bool operator>(const AsciiString &lhs, const char *rhs)
{
	return lhs.compare(rhs) > 0;
}
inline bool operator>(const char *lhs, const AsciiString &rhs)
{
	return rhs.compare(lhs) < 0;
}

inline bool operator==( const AsciiString &lhs, const AsciiString &rhs )
{
	return lhs.compare(rhs) == 0;
}
inline bool operator==( const AsciiString &lhs, const char *rhs )
{
	return lhs.compare(rhs) == 0;
}
inline bool operator==( const char *lhs, const AsciiString &rhs )
{
	return rhs.compare(lhs) == 0;
}

inline bool operator!=( const AsciiString &lhs, const AsciiString &rhs )
{
	return lhs.compare(rhs) != 0;
}
inline bool operator!=( const AsciiString &lhs, const char *rhs )
{
	return lhs.compare(rhs) != 0;
}
inline bool operator!=( const char *lhs, const AsciiString &rhs )
{
	return rhs.compare(lhs) != 0;
}

#endif
