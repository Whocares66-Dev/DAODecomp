// The original translation unit of the object 0x0053D4E0..0x0053DAB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeEmitterGroup.h"
#include "GraphicsStructures/Object.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialSemantic.h"
#include "SmartData/Attribute.h"

#include "Graphics/IRenderableNode.h"
#include "ECBase/ECString.h"
#include "Graphics/Batch.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Renderer/EclipseUmbraScene.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"

bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

// From
// src/Rendering/0x0053D4E0_GraphicsStructures_ObjectNodeEmitterGroup_GetMemoryFootprint.cpp
// FUNCTION: 0x0053D4E0
void GraphicsStructures::ObjectNodeEmitterGroup::GetMemoryFootprint(int *bytes, int *extra)
{
    int *b = bytes;
    int *e = extra;
    int baseBytes;
    int baseExtra;
    *b = 0;
    *e = 0;
    *b += 0x250;
    ObjectNode::GetMemoryFootprint(&baseBytes, &baseExtra);
    *b += baseBytes;
    *e += baseExtra;
}

// From
// src/Rendering/0x0053D520_GraphicsStructures_ObjectNodeEmitterGroup_Render.cpp
// FUNCTION: 0x0053D520
void GraphicsStructures::ObjectNodeEmitterGroup::Render(Renderer::RenderContext *context)
{
    unsigned count = emitters.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNodeEmitter *e = emitters[i];
        e->Render(context);
    }
}

// From
// src/Rendering/0x0053D5A0_GraphicsStructures_ObjectNodeEmitterGroup_UpdateBonePalette.cpp
// FUNCTION: 0x0053D5A0
void GraphicsStructures::ObjectNodeEmitterGroup::UpdateBonePalette()
{
    unsigned count = emitters.size();
    for (unsigned i = 0; i < count; ++i)
    {
        Graphics::IBaseObject *r = emitters[i]->GetOwnerObject();
        unsigned flags = r->GetFlags();
        if (flags & 0x20)
        {
            emitters[i]->UpdateBonePalette();
        }
    }
}

// FUNCTION: 0x0053D660
void GraphicsStructures::ObjectNodeEmitterGroup::RenderPasses(Renderer::RenderContext *a, Graphics::MaterialPass *pass, unsigned int c)
{
    unsigned count = emitters.size();
    for (unsigned i = 0; i < count; ++i)
    {
        Graphics::MaterialObjectInstance *material = emitters[i]->GetMaterialInstance();
        if (material != 0)
        {
            Graphics::MaterialTechnique *t = material->GetSemantic()->GetTechnique();
            Graphics::MaterialPass *r = t->GetPass(c);
            if (r != 0)
            {
                Graphics::IBaseObject *m = emitters[i]->GetOwnerObject();
                if ((m->GetFlags() & 0x20) != 0)
                    emitters[i]->RenderPasses(a, r, c);
            }
        }
    }
}

static __forceinline GraphicsStructures::ObjectNodeEmitter **FirstEmitter(
    ECBase::ECDynArray<GraphicsStructures::ObjectNodeEmitter *> &emitters)
{
    if (emitters.InlineSize() > 0)
    {
        GraphicsStructures::ObjectNodeEmitter **first = emitters.RawFirst();
        if (first > emitters.RawLast())
            _invalid_parameter_noinfo();
        if (first >= emitters.RawLast())
            _invalid_parameter_noinfo();
        return first;
    }
    return 0;
}

template <>
inline __declspec(noinline) GraphicsStructures::ObjectNodeEmitter **ECBase::ECDynArray<
    GraphicsStructures::ObjectNodeEmitter *>::End()
{
    if (!this->empty())
        return &this->back() + 1;
    return 0;
}

// FUNCTION: 0x0053D790
void GraphicsStructures::ObjectNodeEmitterGroup::SetEmitterCutoffOpacity(float opacity)
{
    ECBase::ECDynArray<ObjectNodeEmitter *> &list = emitters;
    ObjectNodeEmitter **end = list.End();
    ObjectNodeEmitter **emitter = FirstEmitter(list);
    for (; emitter != end; ++emitter)
        (*emitter)->opacity = opacity;
}

// From
// src/Rendering/0x0053D7F0_GraphicsStructures_ObjectNodeEmitterGroup_ObjectNodeEmitterGroup.cpp
// FUNCTION: 0x0053D7F0
GraphicsStructures::ObjectNodeEmitterGroup::ObjectNodeEmitterGroup(Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNode(owner, blueprint), groupBlueprint(0), head(0.0f, 0.0f, 0.0f), unk200(0.0f, 0.0f, 0.0f),
      unk210(0.0f, 0.0f, 0.0f, 1.0f), unk220(0.0f, 0.0f, 0.0f), unk230(0.0f, 0.0f, 0.0f), emitters(0)
{
}

namespace GraphicsStructures
{
using namespace Graphics;

// FUNCTION: 0x0053D9A0
IRenderable *ObjectNodeMesh::GetOwnerRenderable()
{
    return owner;
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x0053D9B0_GraphicsStructures_ObjectNodeEmitterGroup_ObjectNodeEmitterGroup.cpp
// FUNCTION: 0x0053D9B0
GraphicsStructures::ObjectNodeEmitterGroup::~ObjectNodeEmitterGroup()
{
    emitters.Clear(false);
}

// From
// src/Rendering/0x0053DA60_GraphicsStructures_ObjectNodeEmitterGroup_AddEmitter.cpp
// FUNCTION: 0x0053DA60
void GraphicsStructures::ObjectNodeEmitterGroup::AddEmitter(ObjectNodeEmitter *emitterNode)
{
    if (emitters.IndexOf(emitterNode) == -1)
    {
        emitters.push_back(emitterNode);
    }
}

Graphics::IRenderableNode *GraphicsStructures::ObjectNodeEmitterGroup::vf2C()
{
    return this;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// Overrides with the same code as a sibling class's (the linker folded each pair).
namespace GraphicsStructures
{
using namespace Graphics;
IRenderable *GraphicsStructures::ObjectNodeEmitterGroup::GetOwnerRenderable()
{
    return owner;
}

Graphics::IBaseObject *GraphicsStructures::ObjectNodeEmitterGroup::GetOwnerObject()
{
    return owner;
}

float *GraphicsStructures::ObjectNodeEmitterGroup::GetWorldMatrix()
{
    return worldMatrix.Floats();
}

Graphics::MaterialObjectInstance *GraphicsStructures::ObjectNodeEmitterGroup::GetMaterialInstance()
{
    return materialInstance;
}

float *GraphicsStructures::ObjectNodeEmitterGroup::GetModelWorldMatrix()
{
    return objectWorldMatrix.Floats();
}

ECBase::ECString *GraphicsStructures::ObjectNodeEmitterGroup::GetName()
{
    return ObjectNode::GetName();
}

// folded in the exe with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::ObjectNodeEmitterGroup::CollectResourceFootprint(Graphics::MemoryFootprintTally *)
{
}

// folded in the exe with Stub::ReturnFalse_4 (0x0091FC50)
bool GraphicsStructures::ObjectNodeEmitterGroup::vf84(void *)
{
    return false;
}

// folded in the exe with Stub::ReturnFalse_4 (0x0091FC50)
bool GraphicsStructures::ObjectNodeEmitterGroup::vf88(void *)
{
    return false;
}

} // namespace GraphicsStructures
