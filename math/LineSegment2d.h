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
#ifndef LINESEGMENT2D_H
#define LINESEGMENT2D_H

struct __declspec(dllexport) LineSegment2D
{
public:
	typedef Coord2D Point;
	Point start;
	Point end;

	LineSegment2D() {}
	LineSegment2D(const Point &start_, const Point &end_) : start(start_), end(end_) {}
};

#endif