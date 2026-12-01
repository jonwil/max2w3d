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

/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : G                                                            *
 *                                                                                             *
 *                     $Archive:: /Commando/Code/Tools/max2w3d/Utility.cpp                    $*
 *                                                                                             *
 *                      $Author:: Andre_a                                                     $*
 *                                                                                             *
 *                     $Modtime:: 5/08/00 11:51a                                              $*
 *                                                                                             *
 *                    $Revision:: 3                                                           $*
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *  wwGetAbsolutePath  -- Returns the absolute path based on a relative one.                   *
 *  wwInputBox  -- Retrive a string from the user in a nice friendly manner.                   *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */


/*
** Utility.cpp - Implementation of a some convenient features the WIN32 API provides
** that the MAXScript API doesn't.
*/


#include "stdafx.h"
#include <maxscript.h>
#include <maxwrapper\mxsobjects.h>
#include <foundation\arrays.h>
#include <maxstring.h>
#include <macros\define_instantiation_functions.h>

#include "util.h"
#include "w3dappdata.h"
#include "InputDlg.h"
#include "wwstring.h"
#include "widestring.h"

/*
** Let MAXScript know we're implementing new built-in functions.
*/
def_visible_primitive(run_shader_compiler,			"wwRunShaderCompiler");
def_visible_primitive(get_absolute_path,	"wwGetAbsolutePath");
def_visible_primitive(input_box,				"wwInputBox");
def_visible_primitive(ww_is_export_geometry,		"wwIsExportGeometry");
def_visible_primitive(ww_is_export_transform,	"wwIsExportTransform");
def_visible_primitive(ww_is_export_mesh,			"wwIsExportMesh");


Value * run_shader_compiler_cf (Value **arg_list, int count)
{
	check_arg_count("wwRunShaderCompiler", 1, count);
	type_check(arg_list[0], String, L"Run directory");

	char runDir[_MAX_PATH];
	strcpy(runDir, WWStringClass(arg_list[0]->to_string()));
	strcat(runDir, "\\");

	char cmdLine[_MAX_PATH];
	strcpy(cmdLine, runDir);
	strcat(cmdLine, "ShaderAssetBuilder.exe -3dsmax");

	{
		PROCESS_INFORMATION pi;
		STARTUPINFOA si;
		memset(&si, 0, sizeof(si));
		si.cb = sizeof(si);

		if (CreateProcessA(NULL,
			cmdLine,
			NULL, NULL, FALSE,
			CREATE_NEW_CONSOLE,
			NULL, runDir, &si, &pi))
		{
			WaitForSingleObject(pi.hProcess,INFINITE);

			DWORD exitCode;
			if( GetExitCodeProcess(pi.hProcess, &exitCode) )
			{
				if( exitCode != 0 )
				{
					return &false_value;
				}
			}
			CloseHandle(pi.hProcess);
			CloseHandle(pi.hThread);

		}
		else
		{
			return &false_value;
		}
	}

	return &true_value;
}

/***********************************************************************************************
 * get_absolute_path_cf -- Returns the absolute path based on a relative one.                  *
 *                                                                                             *
 * wwGetAbsolutePath - Usage: wwGetAbsolutePath <relative_path> <context>                      *
 *                                                                                             *
 * INPUT: A string containing a relative path, and its context.                                *
 *                                                                                             *
 * OUTPUT: The equivalent absolute path.                                                       *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/4/1999  AJA : Created.                                                                 *
 *=============================================================================================*/
Value * get_absolute_path_cf (Value **arg_list, int count)
{
	// We want an array as an argument
	check_arg_count("wwGetAbsolutePath", 2, count);
	type_check(arg_list[0], String, L"Relative path");
	type_check(arg_list[1], String, L"Context");

	// Grab the arguments out of the array.
	char absolute[MAX_PATH];
	const char *relative = WWStringClass(arg_list[0]->to_string());
	const char *context  = WWStringClass(arg_list[1]->to_string());

	// Turn the relative path into an absolute one.
	Create_Full_Path(absolute, context, relative);

	// Return the absolute path.
	one_typed_value_local(String *abs);
	vl.abs = new String(WideStringClass(absolute));
	return_value(vl.abs);
}


/***********************************************************************************************
 * input_box_cf -- Retrive a string from the user in a nice friendly manner.                   *
 *                                                                                             *
 * wwInputBox - Usage: wwInputBox [caption:'caption'] [label:'label'] [value:'value']          *
 *                                                                                             *
 * INPUT: Three optional named arguments. If they are not given values, defaults are used.     *
 *                                                                                             *
 * OUTPUT: Returns the string entered by the user.                                             *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *=============================================================================================*/
Value * input_box_cf (Value **arg_list, int count)
{
	// Create the input box (but don't show it yet).
	InputDlg input_box(MAXScript_interface->GetMAXHWnd());
	Value *param = NULL;

	// Check the 'caption' parameter.
	param = key_arg(caption);
	if (param && param != &unsupplied)
		input_box.SetCaption(WWStringClass(param->to_string()));

	// Check the 'label' parameter.
	param = key_arg(label);
	if (param && param != &unsupplied)
		input_box.SetLabel(WWStringClass(param->to_string()));

	// Check the 'value' parameter.
	param = key_arg(value);
	if (param && param != &unsupplied)
		input_box.SetValue(WWStringClass(param->to_string()));

	// Show the dialog and let the user enter a value.
	if (input_box.DoModal() == IDCANCEL)
		return &undefined;

	// Return the value the user entered.
	one_typed_value_local(String *val);
	vl.val = new String(WideStringClass(input_box.m_Value));
	return_value(vl.val);
}

Value * ww_is_export_geometry_cf(Value **arg_list, int count)
{
	if ((count == 1) && (arg_list[0]->is_kind_of(class_tag(MAXNode))) ) {
		INode * node = (INode *)(arg_list[0]);
		
		if (node && Is_Geometry(node)) {
			return &true_value;
		}
	}
	return &false_value;
}

Value * ww_is_export_transform_cf(Value **arg_list, int count)
{
	if ((count == 1) && (arg_list[0]->is_kind_of(class_tag(MAXNode))) ) {
		INode * node = (INode *)(arg_list[0]);
		
		if (node && Is_Bone(node)) {
			return &true_value;
		}
	}
	return &false_value;
}

Value * ww_is_export_mesh_cf(Value **arg_list, int count)
{
	if ((count == 1) && (arg_list[0]->is_kind_of(class_tag(MAXNode))) ) {
		INode * node = arg_list[0]->to_node();
		
		if (node && Is_Normal_Mesh(node)) {
			return &true_value;
		}
	}
	return &false_value;
}
