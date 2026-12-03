#include "Renderer/ADSemanticNameAffinity.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"
#include "ECBase/ECString.h"

// From
// src/Rendering/0x0046E500_Renderer_ADSemanticNameAffinity_ADSemanticNameAffinity.cpp
// FUNCTION: 0x0046E500
Renderer::ADSemanticNameAffinity::ADSemanticNameAffinity(const wchar_t *name)
{
    ECBase::ECString local(name);
    unk4 = Graphics::MaterialSemantic::NameToId(local);
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Renderer::ADSemanticNameAffinity::vf08()
{
    return false;
}
