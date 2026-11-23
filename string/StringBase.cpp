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
#include "stringbase.h"
#include "Synchronization.h"
#include <stdio.h>

template <typename T> static inline CriticalSection *GetCriticalSection()
{
	static CriticalSection cs;
	return &cs;
}

template <typename T> static inline T const *FindChar(const T *str, T c)
{
	for ( ; *str != 0; str++ )
	{
		if ( *str == c )
		{
			return str;
		}
	}
	return NULL;
}

static inline bool IsSpace(char c)
{
	return isspace(c) != 0;
}

static inline bool IsSpace(wchar_t c)
{
	return iswspace(c) != 0;
}

static inline char ToLower(char c)
{
	return tolower(c);
}

static inline wchar_t ToLower(wchar_t c)
{
	return towlower(c);
}

static inline char ToUpper(char c)
{
	return toupper(c);
}

static inline wchar_t ToUpper(wchar_t c)
{
	return towupper(c);
}

static inline int VSNPrintF(char *buffer, unsigned int count, const char *format, va_list argptr)
{
	return _vsnprintf(buffer, count, format, argptr);
}

static inline int VSNPrintF(wchar_t *buffer, unsigned int count, const wchar_t *format, va_list argptr)
{
	return _vsnwprintf(buffer, count, format, argptr);
}

template <typename T> static inline T *skipSeps(T *p, T const *seps)
{
	while (*p != 0 && FindChar(seps, *p) != NULL)
	{
		p++;
	}

	return p;
}

template <typename T> static inline T *skipNonSeps(T *p, T const *seps)
{
	while (*p != 0 && FindChar(seps, *p) == NULL)
	{
		p++;
	}

	return p;
}

template <typename T> static inline T *skipWhitespace(T *p)
{
	while (*p && IsSpace(*p))
	{
		p++;
	}

	return p;
}

template <typename T> StringBase<T>::StringBase(const StringBase& stringSrc)
{
	SingleCriticalSectionLock scopedCriticalSection(GetCriticalSection<T>(),SingleCriticalSectionLock::INITIALLY_LOCKED);
	m_data = stringSrc.m_data;

	if (m_data)
	{
		m_data->m_refCount++;
	}

	validate();
}

template <typename T> void StringBase<T>::debugIgnoreLeaks()
{
}

template <typename T> void StringBase<T>::ensureUniqueBufferOfSize(int lengthNeeded, bool preserveData, const CharSource* strToCopy, const CharSource* strToCat)
{
	DASSERT_MSG(lengthNeeded > 0, "Trying to make a string with a negative length???");
	validate();

	if (m_data)
	{
		if (m_data->m_numCharsAllocated > lengthNeeded)
		{
			if (m_data->m_refCount == 1)
			{
				if (strToCopy)
				{
					m_data->m_length = strToCopy->copyToBuffer(m_data->peek());
				}

				if (strToCat)
				{
					m_data->m_length += strToCat->copyToBuffer(&m_data->peek()[m_data->m_length]);
				}

				m_data->peek()[m_data->m_length] = 0;
				return;
			}
		}
		else if (strToCat)
		{
			int newLen = m_data->m_numCharsAllocated + m_data->m_numCharsAllocated / 2;

			if (newLen - 1 > lengthNeeded)
			{
				lengthNeeded = newLen - 1;
			}
		}
	}

	int minBytes = sizeof(Data) + (lengthNeeded + 1) * sizeof(T);

	if (minBytes > 0x7FFF)
	{
		DCRASH("Tried to allocate string of " << minBytes << " chars");
		throw 1;
	}

	int actualBytes = 4 * ((minBytes + 3) / 4);
	Data *newData = (Data *)malloc(actualBytes);
	newData->m_refCount = 1;
	newData->m_numCharsAllocated = (actualBytes - sizeof(Data)) / sizeof(T);

	if (m_data && preserveData)
	{
		memcpy(newData->peek(), m_data->peek(), m_data->m_length * sizeof(T));
		newData->m_length = m_data->m_length;
	}
	else
	{
		newData->m_length = 0;
	}

	if (strToCopy)
	{
		newData->m_length = strToCopy->copyToBuffer(newData->peek());
	}

	if (strToCat)
	{
		newData->m_length += strToCat->copyToBuffer(&newData->peek()[newData->m_length]);
	}

	newData->peek()[newData->m_length] = 0;
	releaseBuffer();
	m_data = newData;
	validate();
}

template <typename T> void StringBase<T>::releaseBuffer()
{
	SingleCriticalSectionLock scopedCriticalSection(GetCriticalSection<T>(),SingleCriticalSectionLock::INITIALLY_LOCKED);
	validate();

	if (m_data)
	{
		if (--m_data->m_refCount == 0)
		{
			free(m_data);
		}

		m_data = 0;
	}

	validate();
}

template <typename T> StringBase<T>::StringBase(const CharSource& source) : m_data(0)
{
	set(source);
}

template <typename T> StringBase<T>::StringBase(const CharType *s) : m_data(0)
{
	set(s);
}

template <typename T> StringBase<T>::StringBase(const CharType *s, int len) : m_data(0)
{
	set(s, len);
}

template <typename T> StringBase<T>::StringBase(CharType c) : m_data(0)
{
	set(&c, 1);
}

template <typename T> StringBase<T>::StringBase(const StringBase& stringSrc, int pos, int len) : m_data(0)
{
	set(stringSrc, pos, len);
}

template <typename T> StringBase<T>::StringBase(const CharType *s, int pos, int len) : m_data(0)
{
	set(s, pos, len);
}

template <typename T> void StringBase<T>::set(const StringBase& stringSrc)
{
	validate();
	SingleCriticalSectionLock scopedCriticalSection(GetCriticalSection<T>(),SingleCriticalSectionLock::INITIALLY_LOCKED);

	if (&stringSrc != this)
	{
		releaseBuffer();

		m_data = stringSrc.m_data;

		if (m_data)
		{
			m_data->m_refCount++;
		}
	}

	validate();
}

template <typename T> void StringBase<T>::set(const CharSource& source)
{
	validate();
	int len = source.getLength();

	if (len)
	{
		ensureUniqueBufferOfSize(len, false, &source, 0);
	}
	else
	{
		releaseBuffer();
	}

	validate();
}

template <typename T> void StringBase<T>::set(const CharType *s, int len)
{
	DASSERT(len >= 0);
	validate();

	if (!m_data || s != m_data->peek())
	{
		if (len)
		{
			ensureUniqueBufferOfSize(len, false, &BufferRefCharSource(s, len), 0);
		}
		else
		{
			releaseBuffer();
		}
	}

	validate();
}

template <typename T> void StringBase<T>::set(const StringBase &stringSrc, int pos, int len)
{
	DASSERT(len >= 0);
	if (len + pos < 0 || pos >= stringSrc.getLength())
	{
		releaseBuffer();
	}
	else
	{
		if (pos < 0)
		{
			len += pos;
			pos = 0;
		}

		if (len + pos >= stringSrc.getLength())
		{
			len = stringSrc.getLength() - pos;
		}

		set(&stringSrc.str()[pos], len);
	}
}

template <typename T> void StringBase<T>::set(const CharType *s, int pos, int len)
{
	DASSERT(len >= 0);
	int length = StringLength(s);

	if (len + pos < 0 || pos >= length)
	{
		releaseBuffer();
	}
	else
	{
		if (pos < 0)
		{
			len += pos;
			pos = 0;
		}

		if (len + pos >= length)
		{
			len = length - pos;
		}

		set(&s[pos], len);
	}
}

template <typename T> typename StringBase<T>::CharType *StringBase<T>::getBufferForRead(int len)
{
	DASSERT_MSG(len>0, "No need to allocate 0 len strings.");
	validate();
	ensureUniqueBufferOfSize(len, false, 0, 0);

	if (m_data)
	{
		m_data->m_length = len;
		m_data->peek()[len] = 0;
	}

	validate();
	return peek();
}

template <typename T> void StringBase<T>::concat(const CharSource &source)
{
	validate();

	int len = source.getLength();

	if (len)
	{
		if (m_data)
		{
			ensureUniqueBufferOfSize(len + getLength(), true, 0, &source);
		}
		else
		{
			set(source);
		}

		validate();
	}
}

template <typename T> void StringBase<T>::concat(const CharType *s, int len)
{
	validate();

	if (len)
	{
		if (m_data)
		{
			ensureUniqueBufferOfSize(len + getLength(), true, 0, &BufferRefCharSource(s, len));
		}
		else
		{
			set(s, len);
		}

		validate();
	}
}

template <typename T> void StringBase<T>::trim()
{
	validate();

	if (m_data)
	{
		T *c = skipWhitespace(peek());

		if (c != peek())
		{
			set(c, getLength() - (c - peek()));
		}

		if (m_data)
		{
			int index = getLength();

			while (index > 0)
			{
				if (!IsSpace(getCharAt(--index)))
				{
					break;
				}

				removeLastChar();
			}
		}
	}

	validate();
}

template <typename T> void StringBase<T>::toLower()
{
	validate();

	if (m_data)
	{
		ensureUniqueBufferOfSize(getLength(), true, 0, 0);
		T *p = m_data->peek();
		T *end = &p[m_data->m_length];

		while (p != end)
		{
			*p = ToLower(*p);
			p++;
		}
	}

	validate();
}

template <typename T> void StringBase<T>::toUpper()
{
	validate();

	if (m_data)
	{
		ensureUniqueBufferOfSize(getLength(), true, 0, 0);
		T *p = m_data->peek();
		T *end = &p[m_data->m_length];

		while (p != end)
		{
			*p = ToUpper(*p);
			p++;
		}
	}

	validate();
}

template <typename T> void StringBase<T>::removeLastChar()
{
	validate();

	if (m_data)
	{
		ensureUniqueBufferOfSize(getLength(), true, 0, 0);
		int newLen = m_data->m_length - 1;

		if (newLen > 0)
		{
			m_data->peek()[newLen] = 0;
			m_data->m_length = newLen;
		}
		else
		{
			releaseBuffer();
		}
	}

	validate();
}

template <typename T> void StringBase<T>::format(const CharType *format, ...)
{
	va_list args;
	va_start(args, format);
	format_va(format, args);
	va_end(args);
}

template <typename T> void StringBase<T>::format_va(const CharType *format, va_list args)
{
	validate();
	T buf[MAX_FORMAT_BUF_LEN];
	int len = VSNPrintF(buf, MAX_FORMAT_BUF_LEN, format, args);

	if (len < 0)
	{
		DCRASH("format_va ran out of buffer space");
	}

	set(buf, len);
	validate();
}

template <typename T> bool StringBase<T>::startsWith(const CharType *p, int len) const
{
	if (*p == 0)
	{
		return true;
	}

	if (getLength() < len)
	{
		return false;
	}

	return StringComparer()(peek(), p, len) == 0;
}

template <typename T> bool StringBase<T>::startsWithNoCase(const CharType *p, int len) const
{
	if (*p == 0)
	{
		return true;
	}

	if (getLength() < len)
	{
		return false;
	}

	return StringNoCaseComparer()(peek(), p, len) == 0;
}

template <typename T> bool StringBase<T>::endsWith(const CharType *p, int len) const
{
	if (*p == 0)
	{
		return true;
	}

	if (getLength() < len)
	{
		return false;
	}

	return StringComparer()(&peek()[getLength() - len], p, len) == 0;
}

template <typename T> bool StringBase<T>::endsWithNoCase(const CharType *p, int len) const
{
	if (*p == 0)
	{
		return true;
	}

	if (getLength() < len)
	{
		return false;
	}

	return StringNoCaseComparer()(&peek()[getLength() - len], p, len) == 0;
}

template <typename T> bool StringBase<T>::isNone() const
{
	static const T noneStr[5] = {'N', 'o', 'n', 'e', 0};
	return compareNoCase(noneStr) == 0;
}

template <typename T> bool StringBase<T>::nextToken(StringBase *tok, const CharType *seps = 0)
{
	if (isEmpty() || tok == this)
	{
		return false;
	}

	if (!seps)
	{
		static const T defaultSeps[5] = {' ', '\n', '\r', '\t', 0};
		seps = defaultSeps;
	}

	T *start = skipSeps(peek(), seps);
	T *end = skipNonSeps(start, seps);

	if (end > start)
	{
		int len = end - start;
		T *tmp = tok->getBufferForRead(len);
		memcpy(tmp, start, len * sizeof(T));
		tmp[len] = 0;
		set(end, getLength() - (end - peek()));
		return true;
	}
	else
	{
		clear();
		tok->clear();
		return false;
	}
}

template class StringBase<char>;
template class StringBase<wchar_t>;
