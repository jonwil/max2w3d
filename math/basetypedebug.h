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
#ifndef BASETYPEDEBUG_H
#define BASETYPEDEBUG_H

inline __declspec(dllexport) Debug& operator<<(Debug& debugStream, const RealRange &range)
{
  debugStream << "[" << range.lo << ", " << range.hi << "]";
  return debugStream;
}

inline __declspec(dllexport) Debug& operator<<(Debug& debugStream, const Coord2D &coord)
{
  debugStream << "(" << coord.x << ", " << coord.y << ")";
  return debugStream;
}

inline __declspec(dllexport) Debug& operator<<(Debug& debugStream, const ICoord2DBase &coord)
{
  debugStream << "(" << coord.x << ", " << coord.y << ")";
  return debugStream;
}

inline __declspec(dllexport) Debug& operator<<(Debug& debugStream, const Region2D &region)
{
  debugStream << region.lo << " - " << region.hi;
  return debugStream;
}

inline __declspec(dllexport) Debug& operator<<(Debug& debugStream, const IRegion2D &region)
{
  debugStream << region.lo << " - " << region.hi;
  return debugStream;
}

inline __declspec(dllexport) Debug& operator<<(Debug& debugStream, const Coord3D &coord)
{
  debugStream << "(" << coord.x << ", " << coord.y << ", " << coord.z << ")";
  return debugStream;
}

inline __declspec(dllexport) Debug& operator<<(Debug& debugStream, const ICoord3D &coord)
{
  debugStream << "(" << coord.x << ", " << coord.y << ", " << coord.z << ")";
  return debugStream;
}

inline __declspec(dllexport) Debug& operator<<(Debug& debugStream, const Region3D &region)
{
  debugStream << region.lo << " - " << region.hi;
  return debugStream;
}

inline __declspec(dllexport) Debug& operator<<(Debug& debugStream, const IRegion3D &region)
{
  debugStream << region.lo << " - " << region.hi;
  return debugStream;
}

inline __declspec(dllexport) Debug& operator<<(Debug& debugStream, const RGBColor &color)
{
  debugStream << "(" << color.red << ", " << color.green << ", " << color.blue << ")";
  return debugStream;
}

inline __declspec(dllexport) Debug& operator<<(Debug& debugStream, const RGBAColorReal &color)
{
  debugStream << "(" << color.red << ", " << color.green << ", " << color.blue << ", " << color.alpha << ")";
  return debugStream;
}

inline __declspec(dllexport) Debug& operator<<(Debug& debugStream, const RGBAColorInt &color)
{
  debugStream << "(" << color.red << ", " << color.green << ", " << color.blue << ", " << color.alpha << ")";
  return debugStream;
}

#endif
