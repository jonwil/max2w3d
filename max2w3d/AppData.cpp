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
 *                     $Archive:: /Commando/Code/Tools/max2w3d/AppData.cpp                    $*
 *                                                                                             *
 *                      $Author:: Greg_h                                                      $*
 *                                                                                             *
 *                     $Modtime:: 9/26/00 4:24p                                               $*
 *                                                                                             *
 *                    $Revision:: 4                                                           $*
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */


/*
** AppData.cpp - Implementation of some Westwood
** extensions to the MAXScript language.
*/

#include "stdafx.h"
#include <maxscript.h>	// Main MAXScript header
#include <maxwrapper\mxsobjects.h>		// MAX* Wrapper objects
#include <maxstring.h>		// MAX String class
#include <macros\define_instantiation_functions.h>	// def_* functions to create static function headers
#include <modstack.h>
#include <maxapi.h>
#include <stdmat.h>

#include "w3dutil.h"	// W3DAppData*Struct accessor functions!
#include "w3ddesc.h"
#include "skindata.h"
#include "skin.h"
#include "w3dmtl.h"
#include "w3dutil.h"
#include "GameMtl.h"
#include "widestring.h"

/*
** Let MAXScript know we're implementing new built-in functions.
*/
def_visible_primitive(copy_app_data,		"wwCopyAppData");
def_visible_primitive(set_origin_app_data,  "wwSetOriginAppData");
def_visible_primitive(get_hierarchy_file,   "wwGetHierarchyFile");


def_visible_primitive(get_export_geo_flag,  "wwGetExportGeoFlag");
def_visible_primitive(set_export_geo_flag,  "wwSetExportGeoFlag");
def_visible_primitive(get_export_bone_flag, "wwGetExportBoneFlag");
def_visible_primitive(set_export_bone_flag, "wwSetExportBoneFlag");
def_visible_primitive(get_bone_name,        "wwGetBoneName");
def_visible_primitive(get_bone_names,       "wwGetBoneNames");
def_visible_primitive(get_bone_weight,      "wwGetBoneWeight");
def_visible_primitive(get_bone_weights,     "wwGetBoneWeights");
def_visible_primitive(set_bone_weight,      "wwSetBoneWeight");
def_visible_primitive(add_bone,             "wwAddBone");
def_visible_primitive(remove_bone,          "wwRemoveBone");
def_visible_primitive(get_bone_list,        "wwGetBoneList");
def_visible_primitive(get_skin_name,        "wwGetSkinName");
def_visible_primitive(get_wsm,              "wwGetWSM");
def_visible_primitive(get_shadow_flag,      "wwGetShadowFlag");
def_visible_primitive(set_shadow_flag,      "wwSetShadowFlag");
def_visible_primitive(get_texture,          "wwGetTexture");
def_visible_primitive(set_texture,          "wwSetTexture");
def_visible_primitive(set_stage_flag,       "wwSetStageFlag");
def_visible_primitive(set_display_flag,     "wwSetDisplayFlag");
def_visible_primitive(get_alpha_test_flag,  "wwGetAlphaTestFlag");
def_visible_primitive(set_alpha_test_flag,  "wwSetAlphaTestFlag");

#include <foundation\numbers.h>
#include <maxwrapper\mxsmaterial.h>

TriObject* GetTriObjectFromNode(INode *node, BOOL &deleteIt) 
{
    deleteIt = FALSE;
    Interface* ip = GetCOREInterface();
    Object *obj = node->EvalWorldState(ip->GetTime()).obj;

    if (obj->CanConvertToType(Class_ID(TRIOBJ_CLASS_ID, 0))) 
    {       
        TriObject *tri = (TriObject *) obj->ConvertToType(ip->GetTime(),Class_ID(TRIOBJ_CLASS_ID, 0));

        if (obj != tri) 
         deleteIt = TRUE;

        return tri;
    }
    else 
        return NULL;
}

Value* get_bone_name_cf (Value** arg_list, int count)
{
    check_arg_count("wwGetBoneName", 3, count);
	 
    type_check(arg_list[0], MAXNode, L"base object");
    type_check(arg_list[1], Integer, L"vertex index");
    type_check(arg_list[2], Integer, L"bone number");

    INode* skinned_node = arg_list[0]->to_node();
    int vertIdx = arg_list[1]->to_int();
    int boneIdx = arg_list[2]->to_int();

    boneIdx--;

    if (boneIdx != 0 && boneIdx != 1)
    {
        const wchar_t* boneIdxFailedMsg = L"bone index must be 1 or 2! Operation failed!";
        one_typed_value_local(String* errmsg);
        vl.errmsg = new String(boneIdxFailedMsg); 
        return_value(vl.errmsg);
    }

    ModContext* pMC = find_skin_mod_context(skinned_node);
    if (!pMC)
        return &undefined;

	SkinDataClass* pSkinData = (SkinDataClass *)pMC->localData;
    if (!pSkinData)
        return &undefined;

    SkinModifierClass* pSkinMod = find_skin_binding(skinned_node);
    if (!pSkinMod)
        return &undefined;

    BOOL bDeleteIt;
    TriObject* triobj = GetTriObjectFromNode(skinned_node, bDeleteIt);
    if (!triobj)
        return &undefined;

    if ( ( triobj->NumPoints() < vertIdx ) || vertIdx < 0 )
    {
        const wchar_t* vertIdxFailedMsg = L"vert index cannot be less than 0 or greater than total vertex count! Operation failed!";
        one_typed_value_local(String* errmsg);
        vl.errmsg = new String(vertIdxFailedMsg); 
        return_value(vl.errmsg);
    }

    int skin_bone_index = pSkinData->VertData[vertIdx].BoneIdx[boneIdx];
    if (skin_bone_index == -1)
    {
        return &undefined;
    }

    SkinWSMObjectClass* pSkinObj = (SkinWSMObjectClass *)pSkinMod->WSMObjectRef;
    if (!pSkinObj)
        return &undefined;

        InfluenceStruct* inf = &(pSkinData->VertData[vertIdx]);
        if(!inf)
            return &undefined;
      
    int weight; 
    if (boneIdx == 0)
        weight = inf->Get_Influence();
    if (boneIdx == 1)
        weight = inf->Get_Secondary_Influence();


    TSTR pBoneName = pSkinObj->Get_Bone(skin_bone_index)->GetName();
    one_typed_value_local(String* boneName);
    vl.boneName = new String(pBoneName);
    return_value(vl.boneName);
}

Value* get_bone_names_cf (Value** arg_list, int count)
{
    check_arg_count("wwGetBoneNames", 2, count);
	 
    type_check(arg_list[0], MAXNode, L"skinned mesh");
    type_check(arg_list[1], Integer, L"bone index");

    INode* skinned_node = arg_list[0]->to_node();
    int boneIdx         = arg_list[1]->to_int();

    boneIdx--;

    ModContext* pMC = find_skin_mod_context(skinned_node);
    if (!pMC)
        return &undefined;

	SkinDataClass* pSkinData = (SkinDataClass *)pMC->localData;
    if(!pSkinData)
        return &undefined;

    SkinModifierClass* pSkinMod = find_skin_binding(skinned_node);
    if(!pSkinMod)
        return &undefined;

    SkinWSMObjectClass* pSkinObj = (SkinWSMObjectClass *)pSkinMod->WSMObjectRef;
    if (!pSkinObj)
        return &undefined;

    BOOL bDeleteIt;
    TriObject* triobj = GetTriObjectFromNode(skinned_node, bDeleteIt);
    if (!triobj)
        return &undefined;

    int vertCount = triobj->NumPoints();

    one_typed_value_local(Array* ar);
    vl.ar = new Array(vertCount);

    for (int i = 0; i < vertCount; i++)
    {
        TSTR boneName = L"undefined";
        int skin_bone_index = pSkinData->VertData[i].BoneIdx[boneIdx];

        if (skin_bone_index != -1)
            boneName = pSkinObj->Get_Bone(skin_bone_index)->GetName();

        vl.ar->append((Name::intern(boneName)));
    }

    return_value(vl.ar);
}

Value* get_bone_weight_cf (Value** arg_list, int count)
{
    check_arg_count("wwGetBoneWeight", 3, count);
	 
    type_check(arg_list[0], MAXNode, L"base object");
    type_check(arg_list[1], Integer, L"vertex index");
    type_check(arg_list[2], Integer, L"bone number");

    INode* skinned_node = arg_list[0]->to_node();
    int vertIdx = arg_list[1]->to_int();
    int boneIdx = arg_list[2]->to_int();

    INode* wsm = find_skin_wsm(skinned_node);
    if(!wsm)
        return &undefined;

    boneIdx--;

    if (boneIdx != 0 && boneIdx != 1)
    {
        const wchar_t* boneIdxFailedMsg = L"bone index must be 1 or 2! Operation failed!";
        one_typed_value_local(String* errmsg);
        vl.errmsg = new String(boneIdxFailedMsg); 
        return_value(vl.errmsg);
    }

    ModContext* pMC = find_skin_mod_context(skinned_node);

	SkinDataClass* pSkinData = (SkinDataClass *)pMC->localData;

    InfluenceStruct* inf = &(pSkinData->VertData[vertIdx]);

    int weight;

    if (boneIdx == 0)
        weight = inf->Get_Influence();
    else if (boneIdx == 1)
        weight = inf->Get_Secondary_Influence();
    else
        return &undefined;

    one_typed_value_local(Integer* boneWeight);
    vl.boneWeight = new Integer(weight);
    return_value(vl.boneWeight);
}

Value* get_bone_weights_cf (Value** arg_list, int count)
{
    check_arg_count("wwGetBoneWeights", 2, count);
	 
    type_check(arg_list[0], MAXNode, L"skinned mesh");
    type_check(arg_list[1], Integer, L"bone index");

    INode* skinned_node = arg_list[0]->to_node();
    int boneIdx         = arg_list[1]->to_int();

    boneIdx--;

    BOOL bDeleteIt;
    TriObject* triobj = GetTriObjectFromNode(skinned_node, bDeleteIt);
    int vertCount = triobj->NumPoints();

    one_typed_value_local(Array* ar);
    vl.ar = new Array(vertCount);

    ModContext* pMC = find_skin_mod_context(skinned_node);

	SkinDataClass* pSkinData = (SkinDataClass *)pMC->localData;
    if(!pSkinData)
        return &undefined;

    for (int i = 0; i < vertCount; i++)
    {
        InfluenceStruct* inf = &(pSkinData->VertData[i]);

        int weight = 0;

        if (boneIdx == 0)
            weight = inf->Get_Influence();
        else if (boneIdx == 1)   
            weight = inf->Get_Secondary_Influence();

        vl.ar->append((Integer::intern(weight)));
    }

    return_value(vl.ar);
}

Value* set_bone_weight_cf (Value** arg_list, int count)
{
    check_arg_count("wwGetBoneWeight", 5, count);
	 
    type_check(arg_list[0], MAXNode, L"skinned object");
    type_check(arg_list[1], Integer, L"vertex index");
    type_check(arg_list[2], Integer, L"bone number");
    type_check(arg_list[3], MAXNode, L"bone node");
    type_check(arg_list[4], Integer, L"weight");

    INode* skinned_node = arg_list[0]->to_node();
    int vertIdx         = arg_list[1]->to_int();
    int boneIdx         = arg_list[2]->to_int();
    INode* bone_node    = arg_list[3]->to_node();
    int weight          = arg_list[4]->to_int();

    boneIdx--;

    if (boneIdx != 0 && boneIdx != 1)
    {
        const wchar_t* boneIdxFailedMsg = L"bone index must be 1 or 2! Operation failed!";
        one_typed_value_local(String* errmsg);
        vl.errmsg = new String(boneIdxFailedMsg); 
        return_value(vl.errmsg);
    }

    ModContext* pMC = find_skin_mod_context(skinned_node);
    if (!pMC)
        return &undefined;

	SkinDataClass* pSkinData = (SkinDataClass *)pMC->localData;
    if (!pMC)
        return &undefined;

    InfluenceStruct* inf = &(pSkinData->VertData[vertIdx]);
    if (!pMC)
        return &undefined;

    INode* wsm = find_skin_wsm(skinned_node);
    if (!wsm)
        return &undefined;

    SkinWSMObjectClass* WSMObjectRef = get_skin_wsm_obj(wsm);
    if (!WSMObjectRef)
        return &undefined;

    int boneindex = WSMObjectRef->Find_Bone(bone_node);
	if (boneindex == -1) 
		return &undefined;

    if (boneIdx == 0)
    {
        int BoneTwoWeight = 100 - weight;

        inf->Set_Influence(boneindex);
        
        int bone_two_index = pSkinData->VertData[vertIdx].BoneIdx[boneIdx+1];

        inf->Set_Secondary_Influence(bone_two_index, BoneTwoWeight);
    }
    else if (boneIdx == 1)
    {
        inf->Set_Secondary_Influence(boneindex, weight);
    }
    else
        return &undefined;

    return &ok;
}

Value* add_bone_cf (Value** arg_list, int count)
{
    check_arg_count("wwAddBone", 2, count);

    type_check(arg_list[0], MAXNode, L"bone");
    type_check(arg_list[1], MAXNode, L"skinned mesh");

    INode* bone_node = arg_list[0]->to_node();
    INode* skinned_node = arg_list[1]->to_node();

    INode* wsm = find_skin_wsm(skinned_node);
    if (!wsm)
        return &undefined;

    SkinWSMObjectClass* WSMObjectRef = get_skin_wsm_obj(wsm);
    if (!WSMObjectRef)
        return &undefined;
    
    WSMObjectRef->Add_Bone(bone_node);

    return &ok;
}

Value* remove_bone_cf (Value** arg_list, int count)
{
    check_arg_count("wwRemoveBone", 2, count);
	 
    type_check(arg_list[0], MAXNode, L"bone");
    type_check(arg_list[1], MAXNode, L"skinned mesh");

    INode* bone_node = arg_list[0]->to_node();
    INode* mesh_node = arg_list[1]->to_node();

    INode* wsm = find_skin_wsm(mesh_node);
    if (!wsm)
        return &undefined;

    SkinWSMObjectClass* WSMObjectRef = get_skin_wsm_obj(wsm);

    if (!WSMObjectRef)
        return &undefined;

    WSMObjectRef->Remove_Bone(bone_node);

    return &ok;
}

Value* get_bone_list_cf (Value** arg_list, int count)
{
    check_arg_count("wwGetBoneList", 1, count);
	 
    type_check(arg_list[0], MAXNode, L"skinned mesh");

    INode* skinned_node = arg_list[0]->to_node();

    INode* wsm = find_skin_wsm(skinned_node);
    if (!wsm)
        return &undefined;

    SkinWSMObjectClass* WSMObjectRef = get_skin_wsm_obj(wsm);
    if (!WSMObjectRef)
        return &undefined;

    int boneCount = WSMObjectRef->Num_Bones();

    one_typed_value_local(Array* ar);
    vl.ar = new Array(boneCount);

    INodeTab& boneList = WSMObjectRef->Get_Bone_List();
    for (int i = 0; i < boneCount; i++)
    {
        TSTR boneName = L"undefined";
        if(boneList[i])
            boneName = boneList[i]->GetName();

        vl.ar->append((Name::intern(boneName)));
    }

    return_value(vl.ar);
}

Value* get_wsm_cf (Value** arg_list, int count)
{
    check_arg_count("wwGetWSM", 1, count);
	 
    type_check(arg_list[0], MAXNode, L"skinned mesh");

    INode* skinned_node = arg_list[0]->to_node();

    INode* wsm = find_skin_wsm(skinned_node);
    
    if(!wsm)
    {
        return &undefined;
    }
    else
    {
        TSTR WSMName = wsm->GetName();
        one_typed_value_local(String* cWSMName);
        vl.cWSMName = new String(WSMName);
        return_value(vl.cWSMName);
    }
}

Value* get_skin_name_cf (Value** arg_list, int count)
{
    check_arg_count("wwGetSkinName", 1, count);
	 
    type_check(arg_list[0], MAXNode, L"skinned_mesh");

    INode* skinned_mesh = arg_list[0]->to_node();

    SkinModifierClass* skinMod = find_skin_binding(skinned_mesh);
    if(!skinMod)
        return &undefined;

    TSTR pSkinModName = skinMod->GetName(false);
    one_typed_value_local(String* skinmodName);
    vl.skinmodName = new String(pSkinModName);
    return_value(vl.skinmodName);

}

Value* get_export_geo_flag_cf (Value** arg_list, int count)
{
    check_arg_count("wwGetExportGeoFlag", 1, count);
	type_check(arg_list[0], MAXNode, L"Max INode"); 

	INode *node = arg_list[0]->to_node();

    W3DAppData2Struct* node_app_data_2 = GetW3DAppData2(node);

    bool ExportGeomFlag = node_app_data_2->Is_Geometry();
    if(ExportGeomFlag)
    {
        return &true_value;           
    }

    return &false_value; 
}

Value* set_export_geo_flag_cf (Value** arg_list, int count)
{
    check_arg_count("wwSetExportGeoFlag", 2, count);
	type_check(arg_list[0], MAXNode, L"Max INode"); 
    type_check(arg_list[1], Boolean, L"export bone value");

	INode *node = arg_list[0]->to_node();

    int flagOn = 1;
    bool bVal;
    if (flagOn != arg_list[1]->to_bool())
        bVal = false;
    else 
        bVal = true;

    W3DAppData2Struct* node_app_data_2 = GetW3DAppData2(node);

    node_app_data_2->Enable_Export_Geometry(bVal);

    return &ok; 
}

Value* get_export_bone_flag_cf (Value** arg_list, int count)
{
    check_arg_count("wwGetExportBoneFlag", 1, count);
	type_check(arg_list[0], MAXNode, L"Max INode"); 

	INode *node = arg_list[0]->to_node();

    W3DAppData2Struct* node_app_data_2 = GetW3DAppData2(node);

    bool ExportBoneFlag = node_app_data_2->Is_Bone();
    if(ExportBoneFlag)
    {
        return &true_value;           
    }

    return &false_value; 
}

Value* set_export_bone_flag_cf (Value** arg_list, int count)
{
    check_arg_count("wwSetExportBoneFlag", 2, count);
	type_check(arg_list[0], MAXNode, L"Max INode"); 
    type_check(arg_list[1], Boolean, L"export bone value");

	INode *node = arg_list[0]->to_node();

    int flagOn = 1;
    bool bVal;
    if (flagOn != arg_list[1]->to_bool())
        bVal = false;
    else 
        bVal = true;

    W3DAppData2Struct* node_app_data_2 = GetW3DAppData2(node);

    node_app_data_2->Enable_Export_Transform(bVal);

    return &ok; 
}

Value* get_shadow_flag_cf (Value** arg_list, int count)
{
    check_arg_count("wwGetShadowFlag", 1, count);
	type_check(arg_list[0], MAXNode, L"Max INode"); 

	INode *node = arg_list[0]->to_node();

	W3DAppData2Struct* node_app_data_2 = GetW3DAppData2(node);

	node_app_data_2 = node_app_data_2;

    bool ExportShadowFlag = node_app_data_2->Is_Shadow_Enabled();
    if(ExportShadowFlag)
    {
        return &true_value;           
    }

    return &false_value; 
}

Value* set_shadow_flag_cf (Value** arg_list, int count)
{
    check_arg_count("wwSetShadowFlag", 2, count);
	type_check(arg_list[0], MAXNode, L"Max INode");
    type_check(arg_list[1], Boolean, L"shadow enabled value");

	INode *node         = arg_list[0]->to_node();
    int iShadowEnabled = 1;
    bool bShadow;
    if (iShadowEnabled != arg_list[1]->to_bool())
        bShadow = false;
    else 
        bShadow = true;

    W3DAppData2Struct* node_app_data_2 = GetW3DAppData2(node);

    node_app_data_2->Enable_Shadow(bShadow);

    return &ok; 
}


Value* get_texture_cf (Value** arg_list, int count)
{
    check_arg_count("wwGetTexture", 2, count);
    type_check(arg_list[0], MAXMaterial, L"W3D Material");
    type_check(arg_list[1], Integer, L"index number");

    Mtl* mtl = arg_list[0]->to_mtl();
    int idx  = arg_list[1]->to_int();

    if (mtl->ClassID() != GameMaterialClassID)
        return &undefined;

	Texmap* tmap = mtl->GetSubTexmap(idx);

	if (tmap && tmap->ClassID() == Class_ID(BMTEX_CLASS_ID,0)) 
    {
        const wchar_t* tname = ((BitmapTex *)tmap)->GetMapName();
        return (Name::intern(tname));
    }
    else 
        return &undefined;
 
}

Value* set_texture_cf (Value** arg_list, int count)
{
    check_arg_count("wwSetTexture", 3, count);
    type_check(arg_list[0], MAXMaterial, L"W3D Material");
    type_check(arg_list[1], String, L"texture path and texture name");
    type_check(arg_list[2], Integer, L"index number");

    Mtl* mtl      = arg_list[0]->to_mtl();
    const wchar_t* texPath = arg_list[1]->to_string();
    int idx       = arg_list[2]->to_int();

    if (mtl->ClassID() != GameMaterialClassID)
        return &undefined;

	BitmapTex *map = NewDefaultBitmapTex();
	
	StdUVGen *uvGen = map->GetUVGen();
	
	uvGen->SetCoordMapping(UVMAP_EXPLICIT);

	map->SetMapName(texPath);

    mtl->SetSubTexmap(idx, map);

    return &ok;
} 

Value* set_stage_flag_cf (Value** arg_list, int count)
{
    check_arg_count("wwSetStageFlag", 4, count);
    type_check(arg_list[0], MAXMaterial, L"W3D Material");
    type_check(arg_list[1], Integer, L"pass number");
    type_check(arg_list[2], Integer, L"stage number");
    type_check(arg_list[3], Boolean, L"stage flag value");

    GameMtl* mtl = (GameMtl*)(arg_list[0]->to_mtl());
    int pass = arg_list[1]->to_int();
    int stage = arg_list[2]->to_int();

    if (mtl->ClassID() != GameMaterialClassID)
        return &undefined;

    int flagOn = 1;
    bool bVal;
    if (flagOn != arg_list[3]->to_bool())
        bVal = false;
    else 
        bVal = true;

    if (pass < 0 || pass > (mtl->Get_Pass_Count()) )
        return &undefined;

    if (stage < 0 || stage > 2)
        return &undefined;

    mtl->Set_Texture_Enable(pass, stage, bVal);

    return &ok;
}

Value* set_display_flag_cf (Value** arg_list, int count)
{
    check_arg_count(wwSetDisplayFlag, 4, count);
    type_check(arg_list[0], MAXMaterial, L"W3D Material");
    type_check(arg_list[1], Integer, L"pass number");
    type_check(arg_list[2], Integer, L"stage number");
    type_check(arg_list[3], Boolean, L"display flag value");

    GameMtl* mtl = (GameMtl*)(arg_list[0]->to_mtl());
    int pass = arg_list[1]->to_int();
    int stage = arg_list[2]->to_int();

    if (mtl->ClassID() != GameMaterialClassID)
        return &undefined;

    int flagOn = 1;
    bool bVal;
    if (flagOn != arg_list[3]->to_bool())
        bVal = false;
    else 
        bVal = true;

    mtl->Set_Texture_Display(pass, stage, bVal);

    return &ok;
}

Value* set_alpha_test_flag_cf (Value** arg_list, int count)
{
    check_arg_count(wwSetAlphaTestFlag, 3, count);
    type_check(arg_list[0], MAXMaterial, L"W3D Material");
    type_check(arg_list[1], Integer, L"pass number");
    type_check(arg_list[2], Boolean, L"display flag value");

    GameMtl* mtl = (GameMtl*)(arg_list[0]->to_mtl());
    int pass = arg_list[1]->to_int();

    if (mtl->ClassID() != GameMaterialClassID)
        return &undefined;

    int flagOn = 1;
    bool bVal;
    if (flagOn != arg_list[2]->to_bool())
        bVal = false;
    else 
        bVal = true;

    mtl->Set_Alpha_Test(pass, bVal);

    return &ok;
}

Value* get_alpha_test_flag_cf (Value** arg_list, int count)
{
    check_arg_count(wwGetAlphaTestFlag, 2, count);
    type_check(arg_list[0], MAXMaterial, L"W3D Material");
    type_check(arg_list[1], Integer, L"pass number");

    GameMtl* mtl = (GameMtl*)(arg_list[0]->to_mtl());
    int pass = arg_list[1]->to_int();

    if (mtl->ClassID() != GameMaterialClassID)
        return &undefined;

    int iAlpha = mtl->Get_Alpha_Test(pass);

    if (iAlpha == 1) 
        return &true_value;
    else
        return &false_value;
}

/*
**
** MAXScript Function:
** wwCopyAppData - Usage: wwCopyAppData to_node from_node
**
** Copies all AppData associated with from_node to to_node.
** This is needed for W3D flags such as Export Geometry
** and Export Transform to get passed on to their
** instances/copies/references.
*/
Value * copy_app_data_cf (Value **arg_list, int count)
{
	// Verify the number and type of the arguments.
	check_arg_count("wwCopyAppData", 2, count);
	type_check(arg_list[0], MAXNode, L"Target INode");
	type_check(arg_list[1], MAXNode, L"Source INode");

	// Get the INode pointers that were passed in.
	INode *dest_node = arg_list[0]->to_node();
	INode *src_node = arg_list[1]->to_node();

	/*
	** Copy W3DAppData0Struct
	*/
	W3DAppData0Struct *app_data_0 = GetW3DAppData0(src_node);
	if (app_data_0 != NULL) {

		// App Data 0 is now obsolete, not fatal if we don't find one
		W3DAppData0Struct *copy_data_0 = new W3DAppData0Struct;
		if (copy_data_0 == NULL)
			throw RuntimeError(L"Out of memory.");

		// Copy the app data and give it to the target node.
		*copy_data_0 = *app_data_0;
		dest_node->AddAppDataChunk(W3DUtilityClassID, UTILITY_CLASS_ID, W3D_APPDATA_0,
											sizeof(W3DAppData0Struct), copy_data_0);
	}

	/*
	** Copy W3DAppData1Struct
	*/
	W3DAppData1Struct *app_data_1 = GetW3DAppData1(src_node);
	if (app_data_1 == NULL)
		throw RuntimeError(L"Unable to retrieve W3DAppData1Struct from object: ", arg_list[1]);

	W3DAppData1Struct *copy_data_1 = new W3DAppData1Struct;
	if (copy_data_1 == NULL)
		throw RuntimeError(L"Out of memory.");

	// Copy the app data and give it to the target node.
	*copy_data_1 = *app_data_1;
	dest_node->AddAppDataChunk(W3DUtilityClassID, UTILITY_CLASS_ID, W3D_APPDATA_1,
										sizeof(W3DAppData1Struct), copy_data_1);


	/*
	** Copy W3DAppData2Struct
	*/
	W3DAppData2Struct *app_data_2 = GetW3DAppData2(src_node);
	if (app_data_2 == NULL)
		throw RuntimeError(L"Unable to retrieve W3DAppData1Struct from object: ", arg_list[1]);

	W3DAppData2Struct *copy_data_2 = new W3DAppData2Struct;
	if (copy_data_2 == NULL)
		throw RuntimeError(L"Out of memory.");

	// Copy the app data and give it to the target node.
	*copy_data_2 = *app_data_2;
	dest_node->AddAppDataChunk(W3DUtilityClassID, UTILITY_CLASS_ID, W3D_APPDATA_2,
										sizeof(W3DAppData2Struct), copy_data_2);

	/*
	** Copy W3DDazzleAppDataStruct if one is present.
	*/
	W3DDazzleAppDataStruct *dazzle_app_data = GetW3DDazzleAppData(src_node);
	if (dazzle_app_data != NULL) {

		W3DDazzleAppDataStruct *copy_dazzle_data = new W3DDazzleAppDataStruct;
		if (copy_dazzle_data == NULL)
			throw RuntimeError(L"Out of memory.");


		// Copy the app data and give it to the target node.
		*copy_dazzle_data = *dazzle_app_data;
		dest_node->AddAppDataChunk(W3DUtilityClassID, UTILITY_CLASS_ID, W3D_DAZZLE_APPDATA,
											sizeof(W3DDazzleAppDataStruct), copy_dazzle_data);
	}
	
	return &ok;
}



/*
**
** MAXScript Function:
** wwSetOriginAppData - Usage: wwSetOriginAppData origin_node
**
** Sets the AppData associated with the given node to values
** appropriate to an origin. (ie. turn off Export Geometry and
** Export Transform)
*/
Value * set_origin_app_data_cf (Value **arg_list, int count)
{
	// Check the arguments that were passed to this function.
	check_arg_count("wwSetOriginAppData", 1, count);
	type_check(arg_list[0], MAXNode, L"Origin INode");

	// Get the INode that we were given.
	INode *origin = arg_list[0]->to_node();

	// Get the node's W3DAppData2Struct, and modify it accordingly.
	W3DAppData2Struct *data = GetW3DAppData2(origin);
	if (data == NULL)
		throw RuntimeError(L"Unable to retrieve W3DAppData0Struct from object: ", arg_list[0]);

	// Turn off Export Geometry and Export Hierarchy.
	data->Enable_Export_Geometry(false);
	data->Enable_Export_Transform(false);

	return &ok;
}

/*
**
** MAXScript Function:
** wwGetHierarchyFile - Usage: wwGetHierarchyFile()
**
** Returns the relative pathname of the file that will be loaded
** during W3D export to get the hierarchy tree. If no such file
** will be loaded, the return value is the MAXScript undefined.
**
*/
Value * get_hierarchy_file_cf (Value **arg_list, int count)
{
	// Check that we weren't passed any arguments.
	check_arg_count("wwGetHierarchyFile", 0, count);

	// Retrieve the export options from the scene.
	W3dExportOptionsStruct *options = NULL;
	AppDataChunk * appdata = MAXScript_interface->GetScenePointer()->GetAppDataChunk(W3D_EXPORTER_CLASS_ID,SCENE_EXPORT_CLASS_ID,0);
	if (appdata)
		options = (W3dExportOptionsStruct*)(appdata->data);

	// If we didn't get any options, return undefined.
	if (!options)
		return &undefined;

	// Return the relative path to the htree file if it's available.
	// Otherwise, return the absolute path.
	one_typed_value_local(String* htree_file);
	if (options->RelativeHierarchyFilename[0] != 0)
		vl.htree_file = new String(WideStringClass(options->RelativeHierarchyFilename));
	else if (options->HierarchyFilename[0] != 0)
		vl.htree_file = new String(WideStringClass(options->HierarchyFilename));
	else
	{
		// Neither filename is available, return undefined.
		return &undefined;
	}
	return_value(vl.htree_file);
}


