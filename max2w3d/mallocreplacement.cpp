/*
**	Command & Conquer Renegade(tm)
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
#include "stdafx.h"
#undef calloc
#undef free
#undef malloc
#undef realloc
#undef _msize
#include <malloc.h>
#include <string.h>

void *calloc(size_t num, size_t size)
{
	return (*MAX_calloc)(num,size);
}

void free(void *memblock)
{
	(*MAX_free)(memblock);
}

void *malloc(size_t size)
{
	return (*MAX_malloc)(size);
}

/*size_t _msize(void* memblock)
{
	return (*MAX_msize)(memblock);
}*/

void *realloc(void *memblock, size_t size)
{
	return (*MAX_realloc)(memblock,size);
}

char* _strdup(const char *strSource)
{
	if (!strSource)
		return(NULL);

	char *memory;
	if ((memory = (char *) malloc(strlen(strSource) + 1))!=NULL)
		return(strcpy(memory,strSource));

	return(NULL);
}

wchar_t* _wcsdup(const wchar_t *strSource)
{
	if (!strSource)
		return(NULL);

	wchar_t *memory;

	if ((memory = (wchar_t *) malloc((wcslen(strSource)+1) * sizeof(wchar_t)))!=NULL)
		return(wcscpy(memory,strSource));

	return(NULL);
}

unsigned char* _mbsdup(const unsigned char *strSource)
{
	return (unsigned char *)_strdup((const char *)strSource);
}

void __cdecl operator delete(void *p)
{
	MAX_delete(p);
}

void __cdecl operator delete(void *p, const char *, int)
{
	MAX_delete(p);
}

void __cdecl operator delete[](void *p)
{
	MAX_delete_array(p);
}

void __cdecl operator delete[](void *p, const char *, int)
{
	MAX_delete_array(p);
}

void* __cdecl operator new(size_t size)
{
	return MAX_new(size);
}

void* __cdecl operator new(size_t size, const char *, int)
{
	return MAX_new(size);
}

void* __cdecl operator new[](size_t size)
{
	return MAX_new_array(size);
}

void* __cdecl operator new[](size_t size, const char *, int)
{
	return MAX_new_array(size);
}
