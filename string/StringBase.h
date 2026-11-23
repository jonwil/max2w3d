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
#ifndef STRINGBASE_H
#define STRINGBASE_H
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <utility>
#include "debug.h"

inline int StringLength(const char *str)
{
	return str != 0 ? strlen(str) : 0;
}

inline int StringLength(const wchar_t *str)
{
	return str != 0 ? wcslen(str) : 0;
}

struct StringComparer
{
	int operator()(const char *str1, const char *str2, int len) const
	{
		return memcmp(str1, str2, len);
	}

	int operator()(const wchar_t *str1, const wchar_t *str2, int len) const
	{
		while (len > 0)
		{
			if (*str1 != *str2)
			{
				return *str1 - *str2;
			}

			str1++;
			str2++;
			--len;
		}

		return 0;
	}
};

struct StringNoCaseComparer
{
	int operator()(const char *str1, const char *str2, int len) const
	{
		return _memicmp(str1, str2, len);
	}

	int operator()(const wchar_t *str1, const wchar_t *str2, int len) const
	{
		while (len > 0)
		{
			wchar_t c1 = towlower(*str1);
			wchar_t c2 = towlower(*str2);

			if (c1 != c2)
			{
				return c1 - c2;
			}

			str1++;
			str2++;
			--len;
		}

		return 0;
	}
};

template <typename T, typename Cmp> inline int Compare(const T *str1, int len1, const T *str2, int len2, Cmp cmp)
{
	int result = cmp(str1, str2, len1 < len2 ? len1 : len2);

	if (result != 0)
	{
		return result;
	}

	return len1 - len2;
}

template <typename T> class CharSource
{
public:
	typedef T CharType;
	int getLength() const;
	int copyToBuffer(CharType *buf) const;
	void copyToBuffer(CharType *buf, int pos, int length) const;

protected:
	~CharSource() {}

private:
	virtual int doGetLength() const = 0;
	virtual int doCopyToBuffer(CharType *buf) const = 0;
	virtual void doCopyToBuffer(CharType *buf, int pos, int length) const = 0;
};

template <typename T> inline int CharSource<T>::getLength() const
{
	int result = doGetLength();
	DASSERT(result >= 0);
	return result;
}

template <typename T> inline int CharSource<T>::copyToBuffer(CharType *buf) const
{
	DASSERT(buf != NULL || this->getLength() == 0);
	return doCopyToBuffer(buf);
}

template < typename T > inline void CharSource< T >::copyToBuffer( CharType * buf, int pos, int length ) const
{
	DASSERT(buf != NULL || this->getLength() == 0);
	DASSERT(pos >= 0 && pos <= this->getLength());
	DASSERT(length >= 0 && pos + length <= this->getLength());
	doCopyToBuffer( buf, pos, length );
}

template <typename T> class BufferRefCharSource : public CharSource<T>
{
public:
	typedef typename CharSource<T>::CharType CharType;
	BufferRefCharSource(const CharType *buf, int length);

private:
	const CharType *m_buf;
	int m_length;

	virtual int doGetLength() const { return m_length; }
	virtual int doCopyToBuffer(CharType *buf) const;
	virtual void doCopyToBuffer(CharType *buf, int pos, int length) const;
};

template <typename T> BufferRefCharSource<T>::BufferRefCharSource(CharType const *buf, int length) : m_buf(buf), m_length(length)
{
	DASSERT(buf != NULL || length == 0);
	DASSERT(length >= 0);
}

template <typename T> int BufferRefCharSource<T>::doCopyToBuffer(CharType *buf) const
{
	memcpy(buf, m_buf, m_length * sizeof(CharType));
	return m_length;
}

template <typename T> void BufferRefCharSource<T>::doCopyToBuffer(CharType *buf, int pos, int length) const
{
	memcpy(buf, m_buf + pos, length * sizeof(CharType));
}

template <typename T> class __declspec(dllexport) StringBase
{
public:
	typedef T CharType;
	typedef ::CharSource<CharType> CharSource;
	typedef ::BufferRefCharSource<CharType> BufferRefCharSource;

private:
	friend class AsciiString;
	friend class UnicodeString;

	struct Data
	{
		unsigned int m_refCount;
		unsigned short m_length;
		unsigned short m_numCharsAllocated;
		inline T *peek() { return (T*)(this+1); }
	};

	inline void validate() const {}
	Data *m_data;

	T *peek() const;
	void releaseBuffer();
	void ensureUniqueBufferOfSize(int lengthNeeded, bool preserveData, const CharSource *strToCopy, const CharSource *strToCat);
	StringBase();
	StringBase(const CharSource &source);
	StringBase(const StringBase &stringSrc);
	StringBase(const CharType *s);
	StringBase(const CharType *s, int len);
	explicit StringBase(CharType c);
	StringBase(const StringBase &stringSrc, int pos, int len);
	StringBase(const CharType *s, int pos, int len);
	~StringBase();

public:
	struct less_than_nocase
	{
		bool operator()(const StringBase &t1, const StringBase &t2) const
		{
			return (t1.compareNoCase(t2) < 0);
		}
	};

	enum
	{
		MAX_FORMAT_BUF_LEN = 8192,
		MAX_LEN = 32767
	};

	int getLength() const;
	bool isEmpty() const;
	void clear();
	CharType getCharAt(int index) const;
	const CharType *str() const;
	CharType *getBufferForRead(int len);
	void set(const CharSource &stringSrc);
	void set(const CharType *s, int len);
	void set(const CharType *s) { set(s, StringLength(s)); }
	void set(const StringBase &stringSrc);
	void set(CharType c) { set(&c, 1); }
	void set(const StringBase &stringSrc, int pos, int len);
	void set(const CharType *s, int pos, int len);
	void swap(StringBase &other);
	void concat(const CharSource &source);
	void concat(const CharType *s, int len);
	void concat(const CharType *s) { concat(s, StringLength(s)); }
	void concat(const StringBase &stringSrc) { concat(stringSrc.str(), stringSrc.getLength()); }
	void concat(CharType c) { concat(&c, 1); }
	void trim();
	void toLower();
	void toUpper();
	void removeLastChar();
	void format(const CharType *format, ...);
	void format_va(const CharType *format, va_list args);
	void format_va(const StringBase &format, va_list args) { format_va(format.str(), args); }
	int compare(const CharType *s, int len) const;
	int compare(const CharType *s) const { return compare(s, StringLength(s)); }
	int compare(const StringBase &stringSrc) const { return compare(stringSrc.str(), stringSrc.getLength()); }
	int compare(CharType ch) const { return compare(&ch, 1); }
	int compareNoCase(const CharType *s, int len) const;
	int compareNoCase(const CharType *s) const { return compareNoCase(s, StringLength(s)); }
	int compareNoCase(const StringBase &stringSrc) const { return compareNoCase(stringSrc.str(), stringSrc.getLength()); }
	int compareNoCase(CharType ch) const { return compareNoCase(&ch, 1); }
	const CharType *find(CharType c) const;
	const CharType *reverseFind(CharType c) const;
	bool startsWith(const CharType *p, int len) const;
	bool startsWith(const CharType *p) const { return startsWith(p, StringLength(p)); }
	bool startsWith(const StringBase &stringSrc) const { return startsWith(stringSrc.str(), stringSrc.getLength()); }
	bool startsWithNoCase(const CharType *p, int len) const;
	bool startsWithNoCase(const CharType *p) const { return startsWithNoCase(p, StringLength(p)); }
	bool startsWithNoCase(const StringBase &stringSrc) const { return startsWithNoCase(stringSrc.str(), stringSrc.getLength()); }
	bool endsWith(const CharType *p, int len) const;
	bool endsWith(const CharType *p) const { return endsWith(p, StringLength(p)); }
	bool endsWith(const StringBase &stringSrc) const { return endsWith(stringSrc.str(), stringSrc.getLength()); }
	bool endsWithNoCase(const CharType *p, int len) const;
	bool endsWithNoCase(const CharType *p) const { return endsWithNoCase(p, StringLength(p)); }
	bool endsWithNoCase(const StringBase &stringSrc) const { return endsWithNoCase(stringSrc.str(), stringSrc.getLength()); }
	bool nextToken(StringBase *tok, const CharType *seps = 0);
	bool isNone() const;
	bool isNotEmpty() const { return !isEmpty(); }
	bool isNotNone() const { return !isNone(); }
	StringBase &operator=(const StringBase &stringSrc);
	void debugIgnoreLeaks();
};

template <typename T> inline typename StringBase<T>::CharType *StringBase<T>::peek() const
{
	DASSERT_MSG(m_data, "null string ptr");
	validate();
	return m_data->peek();
}

template <typename T> inline StringBase<T>::StringBase() : m_data(0)
{
	validate();
}

template <typename T> inline StringBase<T>::~StringBase()
{
	validate();
	releaseBuffer();
}

template <typename T> inline int StringBase<T>::getLength() const
{
	validate();
	return m_data ? int(m_data->m_length) : 0;
}

template <typename T> inline bool StringBase<T>::isEmpty() const
{
	validate();
	return m_data == 0 || m_data->m_length == 0;
}

template <typename T> inline void StringBase<T>::clear()
{
	validate();
	releaseBuffer();
	validate();
}

template <typename T> inline void StringBase<T>::swap(StringBase & other)
{
	validate();
	std::swap(m_data, other.m_data);
	validate();
}

template <typename T> inline typename StringBase<T>::CharType StringBase<T>::getCharAt(int index) const
{
	DASSERT_MSG(index >= 0 && index < getLength(), "bad index in getCharAt");
	validate();
	return m_data != 0 ? peek()[index] : 0;
}

template <typename T> inline const typename StringBase<T>::CharType *StringBase<T>::str() const
{
	validate();
	static const CharType TheNullChr = 0;
	return m_data ? peek() : &TheNullChr;
}

template <typename T> inline StringBase<T>& StringBase<T>::operator=(const StringBase& stringSrc)
{
	set(stringSrc);
	return *this;
}

template <typename T> inline int StringBase<T>::compare(const CharType *s, int len) const
{
	validate();
	return Compare(str(), getLength(), s, len, StringComparer());
}

template <typename T> inline int StringBase<T>::compareNoCase(const CharType *s, int len) const
{
	validate();
	return Compare(str(), getLength(), s, len, StringNoCaseComparer());
}

template <typename T> inline const typename StringBase<T>::CharType *StringBase<T>::find(CharType c) const
{
	CharType const *p = str();
	CharType const *end = p + getLength();
	for (; p != end; p++)
	{
		if (*p == c)
		{
			return p;
		}
	}
	return 0;
}

template <typename T> inline const typename StringBase<T>::CharType *StringBase<T>::reverseFind(CharType c) const
{
	CharType const *end = str();
	CharType const *p = end + getLength();
	while (p != end)
	{
		if (*--p == c)
		{
			return p;
		}
	}
	return 0;
}

#endif
