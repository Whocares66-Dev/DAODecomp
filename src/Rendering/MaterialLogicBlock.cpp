#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialLogicBlock.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"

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

// folded in the exe with GEvent::IsSignaled (0x00507270)
bool Graphics::MaterialLogicBlock::IsValid()
{
    return flag18;
}

// From src/Rendering/0x00507280_Graphics_MaterialLogicBlock_TestsPass.cpp
// FUNCTION: 0x00507280
unsigned char Graphics::MaterialLogicBlock::TestsPass(void *device)
{
    unsigned char bl = 1;
    Graphics::GraphicsCapabilitiesDriver *t = ((Graphics::GraphicsDriver *)device)->GetCapabilities();
    unsigned char noDetail = g_graphicsDetailLevel == 0;
    if (unk1C & 3)
    {
        if (unk1C & 2)
        {
            bl = (bl == noDetail) ? bl : (t->IsShaderModel(2) & 1);
        }
        if (unk1C & 1)
        {
            if (noDetail == 1)
            {
                return 0;
            }
            bl = bl & t->IsShaderModel(3);
        }
        if (bl == 0)
        {
            goto done;
        }
    }
    if (unk1C & 0x1c)
    {
        unsigned char r = 0;
        switch (g_graphicsDetailLevel)
        {
        case 3:
            r = ((unsigned)unk1C >> 2) & 1;
        case 2:
            r |= ((unsigned)unk1C >> 3) & 1;
        case 1:
            r |= ((unsigned)unk1C >> 4) & 1;
        }
        bl &= r;
    }
done:
    return bl;
}

// From src/Rendering/0x00507330_Graphics_MaterialLogicBlock_Validate.cpp
// FUNCTION: 0x00507330
bool Graphics::MaterialLogicBlock::Validate()
{
    if (technique14)
    {
        if (children.size())
            flag18 = false;
        if (!technique14->IsValid())
            flag18 = false;
    }
    if (flag18)
    {
        unsigned i = children.size();
        while (i)
        {
            --i;
            if (!children[i]->Validate())
            {
                flag18 = false;
                break;
            }
        }
    }
    return flag18;
}

// From src/Rendering/0x005073C0_Graphics_MaterialLogicBlock_SelectTechnique.cpp
// FUNCTION: 0x005073C0
Graphics::MaterialTechnique *Graphics::MaterialLogicBlock::SelectTechnique(void *device)
{
    if (!TestsPass(device))
    {
        return 0;
    }
    if (technique14 != 0)
    {
        bool ok = technique14->ValidatePasses();
        if (ok == 0)
        {
            flag18 = ok;
            return 0;
        }
        return technique14;
    }
    unsigned int count = children.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        MaterialLogicBlock *child = children[i];
        MaterialTechnique *r = child->SelectTechnique(device);
        if (r != 0)
        {
            return r;
        }
    }
    flag18 = false;
    return 0;
}

// From
// src/Rendering/0x00507450_Graphics_MaterialLogicBlock_GetMemoryFootprint.cpp
// FUNCTION: 0x00507450
void Graphics::MaterialLogicBlock::GetMemoryFootprint(int *systemBytes, int *otherBytes)
{
    int system, other;
    *systemBytes = 0;
    *otherBytes = 0;
    *systemBytes += sizeof(*this);
    int count = children.size();
    for (int i = 0; i < count; ++i)
    {
        (*children.GetOrDefault(i))->GetMemoryFootprint(&system, &other);
        *systemBytes += system;
        *otherBytes += other;
    }
    if (technique14)
    {
        technique14->GetMemoryFootprint(&system, &other);
        *systemBytes += system;
        *otherBytes += other;
    }
}

// From src/Rendering/0x00507500_Graphics_MaterialLogicBlock_VisitShaders.cpp
// FUNCTION: 0x00507500
void Graphics::MaterialLogicBlock::VisitShaders(void *visitor)
{
    if (technique14)
        technique14->VisitShaders(visitor);
    for (unsigned i = 0; i < children.size(); ++i)
    {
        children[i]->VisitShaders(visitor);
    }
}

// From
// src/Rendering/0x00507570_Graphics_MaterialLogicBlock_MaterialLogicBlock.cpp
// FUNCTION: 0x00507570
Graphics::MaterialLogicBlock::~MaterialLogicBlock()
{
    if (technique14)
    {
        delete technique14;
        technique14 = 0;
    }
    unsigned i = children.size();
    while (i)
    {
        --i;
        delete children[i];
    }
}

// From
// src/Rendering/0x00507650_Graphics_MaterialLogicBlock_MaterialLogicBlock.cpp
// FUNCTION: 0x00507650
Graphics::MaterialLogicBlock::MaterialLogicBlock() : children(0)
{
    unk1C = 0;
    technique14 = 0;
    flag18 = true;
}

// From src/Rendering/0x005076C0_Graphics_MaterialLogicBlock_AddChild.cpp
// FUNCTION: 0x005076C0
void Graphics::MaterialLogicBlock::AddChild(MaterialLogicBlock *child)
{
    if (child != 0)
    {
        children.push_back(child);
    }
}

void Graphics::MaterialLogicBlock::SetTestFlags(unsigned int flags)
{
    unk1C = flags;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::MaterialLogicBlock::SetName(ECBase::ECString const &)
{
}
