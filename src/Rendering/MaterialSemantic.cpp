#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialLogicBlock.h"

namespace D3DDriver
{
class D3DGraphicsDriverManager
{
  public:
    static D3DGraphicsDriverManager *Get();
    virtual void *unk0();
    virtual void *unk4();
    virtual void *unk8();
    virtual void *unkC();
    virtual void *unk10();
    virtual void *unk14();
    virtual void *unk18();
    virtual void *GetDevice();
};
} // namespace D3DDriver

class GEvent
{
  public:
    bool IsSignaled() const;
};

namespace Graphics
{
unsigned long long ParseMaterialCategories(const wchar_t *text);
}

// From src/Rendering/0x004F6A60_Graphics_MaterialSemantic_GetCategories.cpp
// FUNCTION: 0x004F6A60
__int64 Graphics::MaterialSemantic::GetCategories()
{
    return categories;
}

// From src/Rendering/0x004F6A80_Graphics_MaterialSemantic_GetTechnique.cpp
// FUNCTION: 0x004F6A80
Graphics::MaterialTechnique *Graphics::MaterialSemantic::GetTechnique()
{
    return selectedTechnique;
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
    void *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetDevice();
    selectedTechnique = static_cast<MaterialTechnique *>(techniqueTree->SelectTechnique(dev));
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
    if (*(unsigned int *)((char *)&name + 20) == 0)
        isValid = false;
    if (techniqueTree == 0 || !reinterpret_cast<GEvent *>(techniqueTree)->IsSignaled())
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
    *p1 = *p1 + *(unsigned int *)((char *)&name + 20) * 2;
    techniqueTree->GetMemoryFootprint(reinterpret_cast<int *>(&first), reinterpret_cast<int *>(&second));
    *p1 = *p1 + (int)first;
    *p2 = *p2 + (int)second;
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
int Graphics::MaterialSemantic::NameToId(const void *name)
{
    ECBase::ECString lower = ((const ECBase::ECString *)name)->ToLowerAscii();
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
