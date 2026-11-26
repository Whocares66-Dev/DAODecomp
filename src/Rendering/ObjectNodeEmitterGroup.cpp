#include "GraphicsStructures/ObjectNodeEmitterGroup.h"
#include "GraphicsStructures/Object.h"

inline Math::Sphere::~Sphere() { }

class Core
{
public:
    template <class T> void VectorClear(bool release);
};

// From src/Rendering/0x0053D4E0_GraphicsStructures_ObjectNodeEmitterGroup_GetMemoryFootprint.cpp
// FUNCTION: 0x0053D4E0
void GraphicsStructures::ObjectNodeEmitterGroup::GetMemoryFootprint(int* bytes, int* extra)
{
    int* b = bytes;
    int* e = extra;
    *b = 0;
    *e = 0;
    *b += 0x250;
    ObjectNode::GetMemoryFootprint((int*)&bytes, (int*)&extra);
    *b += (int)bytes;
    *e += (int)extra;
}

// From src/Rendering/0x0053D520_GraphicsStructures_ObjectNodeEmitterGroup_Render.cpp
// FUNCTION: 0x0053D520
void GraphicsStructures::ObjectNodeEmitterGroup::Render(void* context)
{
    unsigned count = emitters.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNodeEmitter* e = emitters[i];
        e->Render(context);
    }
}

// From src/Rendering/0x0053D5A0_GraphicsStructures_ObjectNodeEmitterGroup_UpdateBonePalette.cpp
// FUNCTION: 0x0053D5A0
void GraphicsStructures::ObjectNodeEmitterGroup::UpdateBonePalette()
{
    unsigned count = emitters.size();
    for (unsigned i = 0; i < count; ++i) {
        Graphics::IBaseObject* r = emitters[i]->GetOwnerObject();
        unsigned flags = r->GetFlags();
        if (flags & 0x20) {
            emitters[i]->UpdateBonePalette();
        }
    }
}

// From src/Rendering/0x0053D7F0_GraphicsStructures_ObjectNodeEmitterGroup_ObjectNodeEmitterGroup.cpp
// FUNCTION: 0x0053D7F0
GraphicsStructures::ObjectNodeEmitterGroup::ObjectNodeEmitterGroup(Object* owner, ObjectNodeBlueprint* blueprint)
    : ObjectNode(owner, blueprint)
    , unk1AC(0)
    , head(0.0f, 0.0f, 0.0f)
    , unk200(0.0f, 0.0f, 0.0f)
    , unk210(0.0f, 0.0f, 0.0f, 1.0f)
    , unk220(0.0f, 0.0f, 0.0f)
    , unk230(0.0f, 0.0f, 0.0f)
    , emitters(0)
{
}

// From src/Rendering/0x0053DA60_GraphicsStructures_ObjectNodeEmitterGroup_AddEmitter.cpp
// FUNCTION: 0x0053DA60
void GraphicsStructures::ObjectNodeEmitterGroup::AddEmitter(ObjectNodeEmitter* emitterNode)
{
    if (emitters.IndexOf(emitterNode) == -1) {
        emitters.push_back(emitterNode);
    }
}

// From src/Rendering/0x0053D9B0_GraphicsStructures_ObjectNodeEmitterGroup_ObjectNodeEmitterGroup.cpp
// FUNCTION: 0x0053D9B0
GraphicsStructures::ObjectNodeEmitterGroup::~ObjectNodeEmitterGroup()
{
    ((Core*)&emitters)->VectorClear<GraphicsStructures::ObjectNodeEmitter*>(false);
}
