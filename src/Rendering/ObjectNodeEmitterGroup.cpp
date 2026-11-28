#include "GraphicsStructures/ObjectNodeEmitterGroup.h"
#include "GraphicsStructures/Object.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialSemantic.h"
#include "SmartData/Attribute.h"

inline Math::Sphere::~Sphere()
{
}

// From
// src/Rendering/0x0053D4E0_GraphicsStructures_ObjectNodeEmitterGroup_GetMemoryFootprint.cpp
// FUNCTION: 0x0053D4E0
void GraphicsStructures::ObjectNodeEmitterGroup::GetMemoryFootprint(int *bytes, int *extra)
{
    int *b = bytes;
    int *e = extra;
    *b = 0;
    *e = 0;
    *b += 0x250;
    ObjectNode::GetMemoryFootprint((int *)&bytes, (int *)&extra);
    *b += (int)bytes;
    *e += (int)extra;
}

// From
// src/Rendering/0x0053D520_GraphicsStructures_ObjectNodeEmitterGroup_Render.cpp
// FUNCTION: 0x0053D520
void GraphicsStructures::ObjectNodeEmitterGroup::Render(void *context)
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
void GraphicsStructures::ObjectNodeEmitterGroup::RenderPasses(void *a, void *pass, void *c)
{
    unsigned count = emitters.size();
    for (unsigned i = 0; i < count; ++i)
    {
        void *material = emitters[i]->GetMaterialInstance();
        if (material != 0)
        {
            Graphics::MaterialTechnique *t =
                (Graphics::MaterialTechnique *)((SmartData::Attribute<Graphics::MaterialSemantic *> *)material)
                    ->Get()
                    ->GetTechnique();
            void *r = t->GetPass((unsigned)c);
            if (r != 0)
            {
                Graphics::IBaseObject *m = emitters[i]->GetOwnerObject();
                if ((m->GetFlags() & 0x20) != 0)
                    emitters[i]->RenderPasses(a, r, c);
            }
        }
    }
}

template <>
std::vector<GraphicsStructures::ObjectNodeEmitter *>::iterator std::vector<
    GraphicsStructures::ObjectNodeEmitter *>::end();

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

// FUNCTION: 0x0053D790
void GraphicsStructures::ObjectNodeEmitterGroup::SetEmitterCutoffOpacity(float opacity)
{
    typedef std::vector<ObjectNodeEmitter *> EmitterVector;
    typedef ObjectNodeEmitter **(EmitterVector::*RawEnd)();
    ECBase::ECDynArray<ObjectNodeEmitter *> &list = emitters;
    ObjectNodeEmitter **end =
        (list.*
         reinterpret_cast<RawEnd>(static_cast<EmitterVector::iterator (EmitterVector::*)()>(&EmitterVector::end)))();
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
