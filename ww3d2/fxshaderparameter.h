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
#ifndef FXSHADERPARAMETER_H
#define FXSHADERPARAMETER_H

#include "wwstring.h"
#include "w3d_file.h"
#include "matrix3d.h"
#include <vector>

class ChunkLoadClass;

namespace FXShader
{
	enum DynamicSetTypes
	{
		DS_DEFAULT = 0, 
		DS_WORLD_TRANSFORMATIONS = 1, 
		DS_CUSTOM_FIRST = 2, 
		DS_CUSTOM_LAST = 5,
		DS_NUMOF
	};

	class Parameter
	{
	public:
		Parameter() { Reset(); }
	    Parameter(const char *name,W3dFXShaderConstantInfo::Type type);
		Parameter(const Parameter &that);
		Parameter& operator=(const Parameter& that);
	    void Reset();
	    bool Load_W3D(ChunkLoadClass &cload);
	    void SetName(const char *name);
	    void SetType(W3dFXShaderConstantInfo::Type type);
	    void SetTextureValue(const char *fullpath);
	    WWStringClass Name;
	    W3dFXShaderConstantInfo::Type Type;
	    WWStringClass TextureValue;
	    float FloatValue[4];
	    int IntValue;
	    bool BoolValue;
	};

	class ParameterList : public std::vector<Parameter>
	{
	public:
		Parameter* GetParameter(const WWStringClass &name)
		{
			iterator i;
			for (i = begin();i != end() && i->Name.Compare_No_Case(name);i++)
			{
			}

			if (i == end())
			{
				return 0;
			}
			else
			{
				return &*i;
			}
		}

		const Parameter* GetParameter(const WWStringClass &name) const
		{
			const_iterator i;
			for (i = begin();i != end() && i->Name.Compare_No_Case(name);i++)
			{
			}

			if (i == end())
			{
				return 0;
			}
			else
			{
				return &*i;
			}
		}
		
		void AddOrSetParameter(const Parameter& parameter)
		{
			iterator i;
			for (i = begin();i != end() && i->Name.Compare_No_Case(parameter.Name);i++)
			{
			}

			if (i == end())
			{
				push_back(parameter);
			}
			else
			{
				*i = parameter;
			}
		}
	};
}

#endif
