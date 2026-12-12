// MaterialTechnique starts at 0x00506E30 with IsValid.

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialLogicBlock.h"

// FUNCTION: 0x00506E30
bool Graphics::MaterialTechnique::IsValid()
{
    return isValid;
}

// folded in the exe with Stub::GetAddress_0x4 (0x006EF100)
ECBase::ECString *Graphics::MaterialTechnique::GetName()
{
    return &name;
}

// Folded with MaterialPass::SetVertexShaderName at 0x00503980.
void Graphics::MaterialTechnique::SetName(const ECBase::ECString &name)
{
    this->name = name;
}

// Folded with TemplateShaderParam<Math::Matrix4x4f>::GetValueAddress at 0x0050FC90.
ECBase::ECDynArray<Graphics::MaterialPass *> *Graphics::MaterialTechnique::GetPasses()
{
    return &passes;
}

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
        Graphics::MaterialPass *p = passes[i];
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
Graphics::MaterialPass *Graphics::MaterialTechnique::GetPass(unsigned int index)
{
    if (passes.size() <= index)
        return 0;
    return passes[index];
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
        if (!passes[i]->IsValid())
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
    *systemBytes = 0;
    *otherBytes = 0;
    *systemBytes += sizeof(MaterialTechnique);
    *systemBytes += name.size() * sizeof(wchar_t);
    int count = passes.size();
    for (int i = 0; i < count; ++i)
    {
        int passBytes, passOther;
        passes[i]->GetMemoryFootprint(&passBytes, &passOther);
        *systemBytes += passBytes;
        *otherBytes += passOther;
    }
}

// From src/Rendering/0x00507020_Graphics_MaterialTechnique_VisitShaders.cpp
// FUNCTION: 0x00507020
void Graphics::MaterialTechnique::VisitShaders(MemoryFootprintTally *tally)
{
    for (unsigned int i = 0; i < passes.size(); ++i)
    {
        passes[i]->VisitShaders(tally);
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
        delete passes[i];
        passes[i] = 0;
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
        pr.Merge(*pass->GetVertexStreamMask());
        passes.push_back(pass);
    }
}

// From src/Rendering/0x00507260_Graphics_MaterialLogicBlock_SetTechnique.cpp
// FUNCTION: 0x00507260
void Graphics::MaterialLogicBlock::SetTechnique(MaterialTechnique *technique)
{
    if (technique14 == 0)
    {
        technique14 = technique;
    }
}
