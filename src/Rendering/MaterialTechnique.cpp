// The original translation unit of the object 0x00506E40..0x00507270 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x00506E40..0x00507270 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <string>
#include <vector>

namespace std
{
template __declspec(noinline) basic_string<wchar_t>::basic_string();

template <> basic_string<wchar_t>::~basic_string();

} // namespace std

#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialEffectPass.h"

template <>
__declspec(noinline) void std::vector<Graphics::MaterialPass *>::push_back(Graphics::MaterialPass *const &value)
{
    if (_Mylast != _Myend)
        *_Mylast++ = value;
    else
        _Insert_n(end(), 1, value);
}

#include "Graphics/MaterialLogicBlock.h"
#include "Stub.h"

extern int g_graphicsDetailLevel;

extern "C" void __cdecl _invalid_parameter_noinfo();

#include <stddef.h>

namespace
{
typedef Graphics::MaterialLogicBlock StdLayoutClass0;

typedef char StdOffset0_children[offsetof(StdLayoutClass0, children) == 0x4 ? 1 : -1];

typedef char StdOffset0_technique14[offsetof(StdLayoutClass0, technique14) == 0x14 ? 1 : -1];

typedef char StdOffset0_flag18[offsetof(StdLayoutClass0, flag18) == 0x18 ? 1 : -1];

typedef char StdOffset0_unk1C[offsetof(StdLayoutClass0, unk1C) == 0x1C ? 1 : -1];

} // namespace

// From src/Rendering/0x00506E40_Graphics_MaterialTechnique_ValidatePasses.cpp
// FUNCTION: 0x00506E40
bool Graphics::MaterialTechnique::ValidatePasses()
{
    if (passesLoaded == 1)
    {
        return true;
    }
    int count = passes.size();
    for (unsigned i = 0; i < (unsigned)count; ++i)
    {
        Graphics::MaterialPass *p = *passes.GetOrDefault(i);
        if (!p->Load())
        {
            return false;
        }
    }
    passesLoaded = 1;
    return true;
}

// From src/Rendering/0x00506EB0_Graphics_MaterialTechnique_GetPass.cpp
// FUNCTION: 0x00506EB0
void *Graphics::MaterialTechnique::GetPass(unsigned int index)
{
    if (passes.size() <= index)
        return 0;
    return *passes.GetOrDefault(index);
}

// From src/Rendering/0x00506F00_Graphics_MaterialTechnique_Validate.cpp
// FUNCTION: 0x00506F00
bool Graphics::MaterialTechnique::Validate()
{
    if (passes.size() == 0)
        isValid = false;
    int count = passes.size();
    for (unsigned i = 0; i < (unsigned)count; ++i)
    {
        MaterialEffectPass *pass = (MaterialEffectPass *)*passes.GetOrDefault(i);
        if (!pass->MaterialEffectPass::Validate())
        {
            isValid = false;
            break;
        }
    }
    return isValid;
}

// From
// src/Rendering/0x00506F80_Graphics_MaterialTechnique_GetMemoryFootprint.cpp
// FUNCTION: 0x00506F80
void Graphics::MaterialTechnique::GetMemoryFootprint(int *systemBytes, int *otherBytes)
{
    int tmpA, tmpB;
    int *piVar2 = systemBytes;
    *piVar2 = 0;
    *otherBytes = 0;
    *piVar2 = *piVar2 + 0x40;
    *piVar2 = *piVar2 + name.size() * 2;
    int count = passes.size();
    for (int i = 0; i < count; ++i)
    {
        reinterpret_cast<IMemoryFootprint *>(*passes.GetOrDefault(i))->GetMemoryFootprint(&tmpA, &tmpB);
        *piVar2 = *piVar2 + tmpA;
        *otherBytes = tmpB + *otherBytes;
    }
}

// From src/Rendering/0x00507020_Graphics_MaterialTechnique_VisitShaders.cpp
// FUNCTION: 0x00507020
void Graphics::MaterialTechnique::VisitShaders(void *visitor)
{
    for (unsigned int i = 0; i < passes.size(); ++i)
    {
        (*passes.GetOrDefault(i))->VisitShaders(visitor);
    }
}

// From
// src/Rendering/0x00507080_Graphics_MaterialTechnique_MaterialTechnique.cpp
// FUNCTION: 0x00507080
Graphics::MaterialTechnique::MaterialTechnique() : name(), isValid(1), passesLoaded(0), canBatch(1), pr(), passes(0)
{
}

// From
// src/Rendering/0x00507100_Graphics_MaterialTechnique_MaterialTechnique.cpp
// FUNCTION: 0x00507100
Graphics::MaterialTechnique::~MaterialTechnique()
{
    int n = passes.size();
    for (unsigned i = 0; i < (unsigned)n; ++i)
    {
        delete *passes.GetOrDefault(i);
        *passes.GetOrDefault(i) = 0;
    }
    passes.Clear(false);
}

// From src/Rendering/0x00507200_Graphics_MaterialTechnique_AddPass.cpp
// FUNCTION: 0x00507200
void Graphics::MaterialTechnique::AddPass(MaterialPass *pass)
{
    if (pass)
    {
        if (!pass->vf1C())
        {
            canBatch = 0;
        }
        reinterpret_cast<VertexStreamMask &>(pr).Merge(*pass->GetVertexStreamMask());
        passes.push_back(pass);
    }
}

// From src/Rendering/0x00507260_Graphics_MaterialLogicBlock_SetTechnique.cpp
// FUNCTION: 0x00507260
void Graphics::MaterialLogicBlock::SetTechnique(void *technique)
{
    if (technique14 == 0)
    {
        technique14 = (MaterialTechnique *)technique;
    }
}

// FUNCTION: 0x0050FC90
ECBase::ECDynArray<Graphics::MaterialPass *> *Graphics::MaterialTechnique::GetPasses()
{
    return &passes;
}

// FUNCTION: 0x00506E30
bool Graphics::MaterialTechnique::IsValid()
{
    return isValid;
}

// folded in the exe with Stub::GetAddress_0x4 (0x006EF100)
std::wstring *Graphics::MaterialTechnique::GetName()
{
    return &name;
}
