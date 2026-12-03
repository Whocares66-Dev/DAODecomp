// The original translation unit of the object 0x0046E320..0x0046E3D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "Renderer/ADMaterialNameAffinity.h"
#include "MaterialObjectRef.h" // verified class header (tools/adopt.py)

class ADNodeBase
{
  public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual MaterialObjectRef *GetMaterial();
};

#include "Renderer/ADSemanticNameAffinity.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"
#include "Renderer/ADIncludesSemanticAffinity.h"

// From src/Rendering/0x0046E320_Renderer_ADMaterialNameAffinity_Matches.cpp
// FUNCTION: 0x0046E320
bool Renderer::ADMaterialNameAffinity::Matches(void *node)
{
    char r = ((ECBase::ECString *)((ADNodeBase *)node)->GetMaterial()->GetName())->EqualsNoCase(&name);
    if (r == 1)
        return true;
    return false;
}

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

// From src/Rendering/0x0046E380_Renderer_ADIncludesSemanticAffinity_Matches.cpp
// FUNCTION: 0x0046E380
bool Renderer::ADIncludesSemanticAffinity::Matches(void *node)
{
    bool result = false;
    MaterialObjectRef *ref = ((ADNodeBase *)node)->GetMaterial();
    if (ref != 0)
    {
        typedef int (MaterialObjectRef::*SlotQuery)();
        SlotQuery query = reinterpret_cast<SlotQuery>(&MaterialObjectRef::CallShaderSlot3);
        int v = (ref->*query)();
        if (v != cachedSlot)
        {
            cachedSlot = v;
            cachedResult = ((Graphics::MaterialObjectInstance *)ref)->HasSemanticAffinity(affinity);
        }
        result = cachedResult;
    }
    return result;
}

int Renderer::ADMaterialNameAffinity::GetKind()
{
    return 3;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Renderer::ADMaterialNameAffinity::Merge(void *)
{}
