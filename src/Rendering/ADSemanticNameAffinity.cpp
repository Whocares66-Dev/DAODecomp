#include "Renderer/ADSemanticNameAffinity.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"
#include "ECBase/ECString.h"

// From src/Rendering/0x0046E350_Renderer_ADSemanticNameAffinity_Matches.cpp
// FUNCTION: 0x0046E350
bool Renderer::ADSemanticNameAffinity::Matches(void *node)
{
    Graphics::MaterialObjectInstance *m =
        (Graphics::MaterialObjectInstance *)((Graphics::IRenderableNode *)node)->GetMaterialInstance();
    if (m->GetSemantic()->GetId() == unk4)
        return true;
    return false;
}

// From
// src/Rendering/0x0046E500_Renderer_ADSemanticNameAffinity_ADSemanticNameAffinity.cpp
// FUNCTION: 0x0046E500
Renderer::ADSemanticNameAffinity::ADSemanticNameAffinity(const wchar_t *name)
{
    ECBase::ECString local(name);
    unk4 = Graphics::MaterialSemantic::NameToId(local);
}
