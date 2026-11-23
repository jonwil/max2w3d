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
#include "fxshaderparameter.h"
#include "templates_typetraits.h"
#include "texture.h"
#include "chunkio.h"
#include <stdlib.h>

namespace FXShader
{
	Parameter::Parameter(const Parameter &that)
	{
		*this = that;
	}

	Parameter::Parameter(const char *name,W3dFXShaderConstantInfo::Type type)
	{
		Reset();
		SetName(name);
		SetType(type);
	}

	Parameter& Parameter::operator=(const Parameter& that)
	{
		SetName(that.Name.str());
		SetType(that.Type);
		SetTextureValue(that.TextureValue.str());
		memcpy(FloatValue, that.FloatValue, sizeof(FloatValue));
		memcpy(&IntValue, &that.IntValue, sizeof(IntValue));
		memcpy(&BoolValue, &that.BoolValue, sizeof(BoolValue));
		return *this;
	}

	void Parameter::Reset()
	{
		Name.clear();
		Type = W3dFXShaderConstantInfo::CT_UNDEFINED;
		TextureValue.clear();
		memset(FloatValue, 0, sizeof(FloatValue));
		memset(&IntValue, 0, sizeof(IntValue));
		memset(&BoolValue, 0, sizeof(BoolValue));
	}

	bool Parameter::Load_W3D(ChunkLoadClass &cload)
	{
		Type = W3dFXShaderConstantInfo::CT_UNDEFINED;

		if (cload.Read(&Type, sizeof(Type)) != sizeof(Type))
		{
			return false;
		}

		int len = 0;

		if (cload.Read(&len, sizeof(len)) != sizeof(len))
		{
			return false;
		}

		if (cload.Read(Name.getBufferForRead(len - 1), len) != len)
		{
			return false;
		}

		if (Type == W3dFXShaderConstantInfo::CT_TEXTURE)
		{
			if (cload.Read(&len, sizeof(len)) != sizeof(len))
			{
				return false;
			}

			if (cload.Read(TextureValue.getBufferForRead(len - 1), len) != len)
			{
				return false;
			}
		}
		else if (Type >= W3dFXShaderConstantInfo::CT_FLOAT && Type <= W3dFXShaderConstantInfo::CT_FLOAT4)
		{
			int s = 4 * Type - 4;

			if (cload.Read(FloatValue, s) != s)
			{
				return false;
			}
		}
		else if (Type == W3dFXShaderConstantInfo::CT_INT)
		{
			if (cload.Read(&IntValue, sizeof(IntValue)) != sizeof(IntValue))
			{
				return false;
			}
		}
		else if (Type == W3dFXShaderConstantInfo::CT_BOOL)
		{
			if (cload.Read(&BoolValue, sizeof(BoolValue)) != sizeof(BoolValue))
			{
				return false;
			}
		}
		else
		{
			DASSERT_MSG(false, "Invalid shader parameter type.");
			return false;
		}

		return true;
	}

	void Parameter::SetName(const char *name)
	{
		Name = name;
	}

	void Parameter::SetType(W3dFXShaderConstantInfo::Type type)
	{
		Type = type;
	}

	void Parameter::SetTextureValue(const char *fullpath)
	{
		char name[256];
		char exten[256];
		char fname[514];
		TextureValue.clear();

		if (fullpath)
		{
			_splitpath(fullpath, 0, 0, name, exten);
			_makepath(fname, 0, 0, name, exten);
			TextureValue = fname;
		}
	}
}
