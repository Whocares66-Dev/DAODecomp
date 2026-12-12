// The original translation unit of the object 0x004F6A60..0x004F6F30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialLogicBlock.h"
#include "Graphics/MaterialTechnique.h"
#include <string.h>
#include <wchar.h>

// FUNCTION: 0x004F6660
unsigned __int64 __cdecl Graphics::ParseMaterialCategory(const wchar_t *token)
{
    if (_wcsicmp(token, L"transparent") == 0)
        return 1ui64;
    if (_wcsicmp(token, L"additive") == 0)
        return 2ui64;
    if (_wcsicmp(token, L"opaque") == 0)
        return 4ui64;
    if (_wcsicmp(token, L"punchthrough") == 0)
        return 8ui64;
    if (_wcsicmp(token, L"debug") == 0)
        return 0x10ui64;
    if (_wcsicmp(token, L"primitive") == 0)
        return 0x20ui64;
    if (_wcsicmp(token, L"emitter") == 0)
        return 0x40ui64;
    if (_wcsicmp(token, L"vista") == 0)
        return 0x80ui64;
    if (_wcsicmp(token, L"Occluder") == 0)
        return 0x100ui64;
    if (_wcsicmp(token, L"terrain") == 0)
        return 0x200ui64;
    if (_wcsicmp(token, L"character") == 0)
        return 0x400ui64;
    if (_wcsicmp(token, L"shadowreceiver") == 0)
        return 0x800ui64;
    if (_wcsicmp(token, L"cloth") == 0)
        return 0x1000ui64;
    if (_wcsicmp(token, L"speedtree") == 0)
        return 0x2000ui64;
    if (_wcsicmp(token, L"static1") == 0)
        return 0x4000ui64;
    if (_wcsicmp(token, L"static2") == 0)
        return 0x8000ui64;
    if (_wcsicmp(token, L"static3") == 0)
        return 0x10000ui64;
    if (_wcsicmp(token, L"static0") == 0)
        return 0x20000ui64;
    if (_wcsicmp(token, L"eye") == 0)
        return 0x40000ui64;
    if (_wcsicmp(token, L"hair") == 0)
        return 0x80000ui64;
    if (_wcsicmp(token, L"weapon") == 0)
        return 0x100000ui64;
    if (_wcsicmp(token, L"sky") == 0)
        return 0x200000ui64;
    if (_wcsicmp(token, L"tooloverlay") == 0)
        return 0x400000ui64;
    if (_wcsicmp(token, L"3dgui") == 0)
        return 0x800000ui64;
    if (_wcsicmp(token, L"face") == 0)
        return 0x1000000ui64;
    if (_wcsicmp(token, L"closeup") == 0)
        return 0x2000000ui64;
    if (_wcsicmp(token, L"2dgui") == 0)
        return 0x4000000ui64;
    if (_wcsicmp(token, L"distortion") == 0)
        return 0x8000000ui64;
    if (_wcsicmp(token, L"prop") == 0)
        return 0x10000000ui64;
    if (_wcsicmp(token, L"emittergroup") == 0)
        return 0x20000000ui64;
    if (_wcsicmp(token, L"MultipassHair") == 0)
        return 0x40000000ui64;
    if (_wcsicmp(token, L"Black") == 0)
        return 0x80000000ui64;
    if (_wcsicmp(token, L"distortion_diffuse") == 0)
        return 0x100000000ui64;
    if (_wcsicmp(token, L"emittersplat") == 0)
        return 0x200000000ui64;
    if (_wcsicmp(token, L"water") == 0)
        return 0x400000000ui64;
    if (_wcsicmp(token, L"transparent_body") == 0)
        return 0x800000000ui64;
    if (_wcsicmp(token, L"StaticBlendFlat") == 0)
        return 0x1000000000ui64;
    if (_wcsicmp(token, L"LowLOD") == 0)
        return 0x2000000000ui64;
    return 0;
}

// FUNCTION: 0x004F6A60
__int64 Graphics::MaterialSemantic::GetCategories()
{
    return categories;
}

// FUNCTION: 0x004F6A70
bool Graphics::MaterialSemantic::IsValid()
{
    return isValid;
}

// From src/Rendering/0x004F6A80_Graphics_MaterialSemantic_GetTechnique.cpp
// FUNCTION: 0x004F6A80
Graphics::MaterialTechnique *Graphics::MaterialSemantic::GetTechnique()
{
    return selectedTechnique;
}

// FUNCTION: 0x004F6A90
int Graphics::Material::GetSerial()
{
    return serial;
}

// folded in the exe with Stub::AssignWString_0x1C (0x0057F630)
void Graphics::Material::SetName(const ECBase::ECString &newName)
{
    name = newName;
}

// From src/Rendering/0x004F6AA0_Graphics_MaterialSemantic_SetTechniqueTree.cpp
// FUNCTION: 0x004F6AA0
void Graphics::MaterialSemantic::SetTechniqueTree(MaterialLogicBlock *tree)
{
    if (!techniqueTree)
        techniqueTree = tree;
}

// From src/Rendering/0x004F6AB0_Graphics_MaterialSemantic_SelectTechnique.cpp
// FUNCTION: 0x004F6AB0
void Graphics::MaterialSemantic::SelectTechnique()
{
    Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    selectedTechnique = techniqueTree->SelectTechnique(dev);
}

// From src/Rendering/0x004F6AD0_Graphics_MaterialSemantic_NotifyPasses.cpp
// FUNCTION: 0x004F6AD0
void Graphics::MaterialSemantic::NotifyPasses(void *arg)
{
    if (techniqueTree)
        techniqueTree->VisitShaders(arg);
}

// From src/Rendering/0x004F6AE0_Graphics_MaterialSemantic_AddCategories.cpp
// FUNCTION: 0x004F6AE0
void Graphics::MaterialSemantic::AddCategories(unsigned int low, unsigned int high)
{
    categoriesLow |= low;
    categoriesHigh |= high;
}

// From src/Rendering/0x004F6B00_Graphics_MaterialSemantic_RemoveCategories.cpp
// FUNCTION: 0x004F6B00
void Graphics::MaterialSemantic::RemoveCategories(unsigned int low, unsigned int high)
{
    categoriesLo &= ~low;
    categoriesHi &= ~high;
}

// From src/Rendering/0x004F6B40_Graphics_ParseMaterialCategories.cpp
// FUNCTION: 0x004F6B40
unsigned long long __cdecl Graphics::ParseMaterialCategories(const wchar_t *list)
{
    unsigned long long r = 0;
    static wchar_t s_buffer[512];
    int n = wcslen(list);
    if ((unsigned)n >= 0x200)
        n = 0x1ff;
    memcpy(s_buffer, list, n * 2);
    s_buffer[n] = 0;
    wchar_t *tok = wcstok(s_buffer, L", ");
    while (tok != 0)
    {
        r |= ParseMaterialCategory(tok);
        tok = wcstok(0, L", ");
    }
    return r;
}

int Graphics::MaterialSemantic::s_nextInstanceId;

int Graphics::MaterialSemantic::s_nextNameId;

WStringMap<int> Graphics::MaterialSemantic::s_idsByName(-1);

// From src/Rendering/0x004F6BC0_Graphics_MaterialSemantic_MaterialSemantic.cpp
// FUNCTION: 0x004F6BC0
Graphics::MaterialSemantic::MaterialSemantic()
{
    isValid = true;
    techniqueTree = 0;
    selectedTechnique = 0;
    instanceId = s_nextInstanceId;
    categoriesLow = 0;
    categoriesHigh = 0;
    id = -1;
    s_nextInstanceId += isValid;
}

// From src/Rendering/0x004F6C40_Graphics_MaterialSemantic_MaterialSemantic.cpp
// FUNCTION: 0x004F6C40
Graphics::MaterialSemantic::~MaterialSemantic()
{
    if (techniqueTree)
    {
        delete techniqueTree;
        techniqueTree = 0;
    }
}

// From src/Rendering/0x004F6CD0_Graphics_MaterialSemantic_Validate.cpp
// FUNCTION: 0x004F6CD0
bool Graphics::MaterialSemantic::Validate()
{
    bool result = false;
    if (name.size() == 0)
        isValid = false;
    if (techniqueTree == 0 || !techniqueTree->IsValid())
        isValid = false;
    if (selectedTechnique == 0)
        isValid = result;
    else
        result = isValid;
    return result;
}

// From
// src/Rendering/0x004F6D10_Graphics_MaterialSemantic_GetMemoryFootprint.cpp
// FUNCTION: 0x004F6D10
void Graphics::MaterialSemantic::GetMemoryFootprint(int *first, int *second)
{
    int *p1 = first;
    *p1 = 0;
    int *p2 = second;
    *p2 = 0;
    *p1 = *p1 + 0x40;
    *p1 = *p1 + name.size() * 2;
    int treeFirst, treeSecond;
    techniqueTree->GetMemoryFootprint(&treeFirst, &treeSecond);
    *p1 = *p1 + treeFirst;
    *p2 = *p2 + treeSecond;
}

// From src/Rendering/0x004F6D60_Graphics_MaterialSemantic_SetCategories.cpp
// FUNCTION: 0x004F6D60
void Graphics::MaterialSemantic::SetCategories(const ECBase::ECString &list)
{
    if (!list.empty())
        categories = ParseMaterialCategories(list.c_str());
}

// From src/Rendering/0x004F6DA0_Graphics_MaterialSemantic_NameToId.cpp
// FUNCTION: 0x004F6DA0
int Graphics::MaterialSemantic::NameToId(const ECBase::ECString &name)
{
    ECBase::ECString lower = name.ToLowerAscii();
    int id = s_idsByName.GetOrDefault(lower);
    if (id != -1)
        return id;
    if (s_idsByName.Insert(lower, s_nextNameId))
    {
        int r = s_nextNameId + 1;
        s_nextNameId = r;
        return r - 1;
    }
    return -1;
}

// From src/Rendering/0x004F6E80_Graphics_MaterialSemantic_SetName.cpp
// FUNCTION: 0x004F6E80
void Graphics::MaterialSemantic::SetName(const ECBase::ECString &n)
{
    name = n;
    id = NameToId(name);
}

// folded in the exe with Stub::GetDword_0x3C (0x004F6A90)
int Graphics::MaterialSemantic::GetId()
{
    return id;
}

// folded in the exe with Stub::GetAddress_0x4 (0x006EF100)
ECBase::ECString *Graphics::MaterialSemantic::GetName()
{
    return &name;
}
