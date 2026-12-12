#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialLogicBlock.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include <stddef.h>

extern int g_graphicsDetailLevel;

// FUNCTION: 0x00507260
void Graphics::MaterialLogicBlock::SetTechnique(MaterialTechnique *value)
{
    if (technique == 0)
    {
        technique = value;
    }
}

// folded in the exe with GEvent::IsSignaled (0x00507270)
bool Graphics::MaterialLogicBlock::IsValid()
{
    return valid;
}

// From src/Rendering/0x00507280_Graphics_MaterialLogicBlock_TestsPass.cpp
// FUNCTION: 0x00507280
unsigned char Graphics::MaterialLogicBlock::TestsPass(Graphics::GraphicsDriver *device)
{
    unsigned char passed = 1;
    Graphics::GraphicsCapabilitiesDriver *caps = device->GetCapabilities();
    unsigned char noDetail = g_graphicsDetailLevel == 0;
    if (testFlags & 3)
    {
        if (testFlags & 2)
        {
            passed = noDetail == 1 ? passed : (caps->IsShaderModel(2) & 1);
        }
        if (testFlags & 1)
        {
            if (noDetail == 1)
            {
                return 0;
            }
            const unsigned char supportsSM3 = caps->IsShaderModel(3);
            passed &= supportsSM3;
        }
    }
    if (passed && (testFlags & 0x1c))
    {
        unsigned char detailMask = 0;
        switch (g_graphicsDetailLevel)
        {
        case 3:
            detailMask = (testFlags >> 2) & 1;
        case 2:
            detailMask |= (testFlags >> 3) & 1;
        case 1:
            detailMask |= (testFlags >> 4) & 1;
        }
        passed &= detailMask;
    }
    return passed;
}

// From src/Rendering/0x00507330_Graphics_MaterialLogicBlock_Validate.cpp
// FUNCTION: 0x00507330
bool Graphics::MaterialLogicBlock::Validate()
{
    if (technique)
    {
        if (children.size())
            valid = false;
        if (!technique->IsValid())
            valid = false;
    }
    if (valid)
    {
        unsigned i = children.size();
        while (i)
        {
            --i;
            if (!children[i]->Validate())
            {
                valid = false;
                break;
            }
        }
    }
    return valid;
}

// From src/Rendering/0x005073C0_Graphics_MaterialLogicBlock_SelectTechnique.cpp
// FUNCTION: 0x005073C0
Graphics::MaterialTechnique *Graphics::MaterialLogicBlock::SelectTechnique(Graphics::GraphicsDriver *device)
{
    if (!TestsPass(device))
    {
        return 0;
    }
    if (technique != 0)
    {
        bool ok = technique->ValidatePasses();
        if (ok == 0)
        {
            valid = ok;
            return 0;
        }
        return technique;
    }
    unsigned int count = children.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        MaterialLogicBlock *child = children[i];
        MaterialTechnique *detailMask = child->SelectTechnique(device);
        if (detailMask != 0)
        {
            return detailMask;
        }
    }
    valid = false;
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
        children[i]->GetMemoryFootprint(&system, &other);
        *systemBytes += system;
        *otherBytes += other;
    }
    if (technique)
    {
        technique->GetMemoryFootprint(&system, &other);
        *systemBytes += system;
        *otherBytes += other;
    }
}

// From src/Rendering/0x00507500_Graphics_MaterialLogicBlock_VisitShaders.cpp
// FUNCTION: 0x00507500
void Graphics::MaterialLogicBlock::VisitShaders(MemoryFootprintTally *tally)
{
    if (technique)
        technique->VisitShaders(tally);
    for (unsigned i = 0; i < children.size(); ++i)
    {
        children[i]->VisitShaders(tally);
    }
}

// From
// src/Rendering/0x00507570_Graphics_MaterialLogicBlock_MaterialLogicBlock.cpp
// FUNCTION: 0x00507570
Graphics::MaterialLogicBlock::~MaterialLogicBlock()
{
    if (technique)
    {
        delete technique;
        technique = 0;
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
    testFlags = 0;
    technique = 0;
    valid = true;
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
    testFlags = flags;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::MaterialLogicBlock::SetName(ECBase::ECString const &)
{
}
