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
#include <windows.h>
#include "coreapi.h"

namespace CoreApi
{
	int WideCharToMultiByte(const wchar_t *src, int srcLen, char *dest, int maxLen)
	{
		return ::WideCharToMultiByte(CP_UTF8, 0, src, srcLen, dest, maxLen, 0, 0);
	}

	int MultiByteToWideChar(const char *src, int srcLen, wchar_t *dest, int maxLen)
	{
		return ::MultiByteToWideChar(CP_UTF8, 0, src, srcLen, dest, maxLen);
	}
}
