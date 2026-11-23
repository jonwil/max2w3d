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
#include "unicodestring.h"
#include "asciistring.h"
#include "coreapi.h"

const UnicodeString UnicodeString::TheEmptyString;

void UnicodeString::format(const UnicodeString *format, ...)
{
	va_list args;
	va_start(args, format);
	format_va(*format, args);
	va_end(args);
}

void UnicodeString::format(const wchar_t *format, ...)
{
	va_list args;
	va_start(args, format);
	format_va(format, args);
	va_end(args);
}

void UnicodeString::translate(const AsciiString &stringSrc)
{
	translate(stringSrc.str());
}

void UnicodeString::translate(const char *stringSrc)
{
	if (stringSrc && *stringSrc)
	{
		int requiredLen = CoreApi::MultiByteToWideChar(stringSrc, -1, 0, 0);
		ensureUniqueBufferOfSize(requiredLen - 1, false, 0, 0);
		int retVal = CoreApi::MultiByteToWideChar(stringSrc, -1, m_data->peek(), requiredLen);

		DFAIL_IF(!retVal)
		{
			clear();
		}
		else
		{
			m_data->m_length = retVal - 1;
		}
	}
	else
	{
		clear();
	}
}

UnicodeString::UnicodeString(const AsciiString &stringSrc)
{
	translate(stringSrc);
}
