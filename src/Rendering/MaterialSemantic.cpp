#include <string>

namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
template<> basic_string<wchar_t>& basic_string<wchar_t>::operator=(const basic_string<wchar_t>&);
}

#include "../../include/Graphics/MaterialSemantic.h"

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void* unk0();
    virtual void* unk4();
    virtual void* unk8();
    virtual void* unkC();
    virtual void* unk10();
    virtual void* unk14();
    virtual void* unk18();
    virtual void* GetDevice();
};
}

class GEvent {
public:
    bool IsSignaled() const;
};

namespace Graphics {
unsigned long long ParseMaterialCategories(const wchar_t* text);
}

namespace std {
template<class K, class V>
struct map {
    V* FUN_006003E0(const K& key);
    unsigned char insert(const K& key, V* value);
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

// From src/Rendering/0x004F6A60_Graphics_MaterialSemantic_GetCategories.cpp
// FUNCTION: 0x004F6A60
__int64 Graphics::MaterialSemantic::GetCategories()
{
    return unk30;
}

// From src/Rendering/0x004F6A80_Graphics_MaterialSemantic_GetTechnique.cpp
// FUNCTION: 0x004F6A80
int Graphics::MaterialSemantic::GetTechnique()
{
    return unk24;
}

// From src/Rendering/0x004F6AA0_Graphics_MaterialSemantic_SetTechniqueTree.cpp
// FUNCTION: 0x004F6AA0
void Graphics::MaterialSemantic::SetTechniqueTree(void* tree)
{
    if (!techniqueTree)
        techniqueTree = tree;
}

// From src/Rendering/0x004F6AB0_Graphics_MaterialSemantic_SelectTechnique.cpp
// FUNCTION: 0x004F6AB0
void Graphics::MaterialSemantic::SelectTechnique()
{
    void* dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetDevice();
    technique = unk20->SelectTechnique(dev);
}

// From src/Rendering/0x004F6AD0_Graphics_MaterialSemantic_NotifyPasses.cpp
// FUNCTION: 0x004F6AD0
void Graphics::MaterialSemantic::NotifyPasses(void* arg)
{
    if (unk20)
        unk20->VisitShaders(arg);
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
    unk38 = true;
    unk20 = 0;
    unk24 = 0;
    instanceId = s_nextInstanceId;
    categoriesLow = 0;
    categoriesHigh = 0;
    id = -1;
    s_nextInstanceId += unk38;
}

// From src/Rendering/0x004F6C40_Graphics_MaterialSemantic_MaterialSemantic.cpp
// FUNCTION: 0x004F6C40
Graphics::MaterialSemantic::~MaterialSemantic()
{
    if (unk20) {
        delete unk20;
        unk20 = 0;
    }
}

// From src/Rendering/0x004F6CD0_Graphics_MaterialSemantic_Validate.cpp
// FUNCTION: 0x004F6CD0
bool Graphics::MaterialSemantic::Validate()
{
    bool result = false;
    if (*(unsigned int*)((char*)&name + 20) == 0)
        unk38 = false;
    if (unk20 == 0 || !reinterpret_cast<GEvent*>(unk20)->IsSignaled())
        unk38 = false;
    if (unk24 == 0)
        unk38 = result;
    else
        result = unk38;
    return result;
}

// From src/Rendering/0x004F6D10_Graphics_MaterialSemantic_GetMemoryFootprint.cpp
// FUNCTION: 0x004F6D10
void Graphics::MaterialSemantic::GetMemoryFootprint(int* first, int* second)
{
    int* p1 = first;
    *p1 = 0;
    int* p2 = second;
    *p2 = 0;
    *p1 = *p1 + 0x40;
    *p1 = *p1 + *(unsigned int*)((char*)&name + 20) * 2;
    unk20->GetMemoryFootprint(reinterpret_cast<int*>(&first), reinterpret_cast<int*>(&second));
    *p1 = *p1 + (int)first;
    *p2 = *p2 + (int)second;
}

// From src/Rendering/0x004F6D60_Graphics_MaterialSemantic_SetCategories.cpp
// FUNCTION: 0x004F6D60
void Graphics::MaterialSemantic::SetCategories(const std::wstring& list)
{
    if (!list.empty())
        categories = ParseMaterialCategories(list.c_str());
}

// From src/Rendering/0x004F6DA0_Graphics_MaterialSemantic_NameToId.cpp
// FUNCTION: 0x004F6DA0
int Graphics::MaterialSemantic::NameToId(const void* name)
{
    static std::map<std::wstring, unsigned int> s_idsByName;
    std::wstring lower = ((String*)name)->ToLowerAscii();
    int id = *(int*)s_idsByName.FUN_006003E0(lower);
    if (id != -1)
        return id;
    if (s_idsByName.insert(lower, (unsigned int*)&s_nextNameId)) {
        int r = s_nextNameId + 1;
        s_nextNameId = r;
        return r - 1;
    }
    return -1;
}

// From src/Rendering/0x004F6E80_Graphics_MaterialSemantic_SetName.cpp
// FUNCTION: 0x004F6E80
void Graphics::MaterialSemantic::SetName(const std::wstring& n)
{
    name = n;
    id = NameToId(name);
}




