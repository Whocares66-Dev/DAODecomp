#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IAnimatableNode.h"
#include "Physics/ISimulatableNode.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeUsePoint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ObjectNodeWeapontrail.h"
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/IObjectNodeTerrain.h"

namespace GraphicsStructures {

class ObjectNodeBoneBlueprint : public ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* a, int* b);
};
}

namespace RenderPassSupport {
// The verified header omits this rendering entry point; no additional state.
class MaterialObjectInstance : public Graphics::MaterialObjectInstance {
public:
    void RenderPasses(void* batch, void* ctx, unsigned flag, unsigned a, unsigned b);
};
}

namespace GraphicsStructures {
class ObjectNodeWeaponBase {
public:
    int pad0[0x60];
};

class IRenderableNodeStandIn {
public:
    int pad0[16];
    char unk40;
    char unk41;
    char unk42;
    void RenderPasses(void* ctx, unsigned a, unsigned b);
};

}

namespace GraphicsStructures {
class ObjectNodeTerrainBlueprint {
public:
    int GetNodeSize();
};
}

namespace GraphicsStructures {

class IMemoryFootprint {
public:
    virtual void Slot0();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
};

class VisObj {
public:
    char pad0[4];
    IMemoryFootprint imf;
};

class ObjectNodeTerrain {
public:
    char pad0[0x160];
    VisObj* unk160;
    void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
};

// From src/Rendering/0x005B0720_GraphicsStructures_ObjectNodeUsePointBlueprint_Instantiate.cpp
// FUNCTION: 0x005B0720
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeUsePointBlueprint::Instantiate(char** arenaCursor, void* a, Object* owner, Object* b, ObjectBlueprint* c, int* d)
{
    ObjectNode* node = static_cast<ObjectNode*>(ObjectNodeUsePoint::Create(*arenaCursor, owner, this));
    *arenaCursor += 0x180;
    InitNode(owner, a, node, d);
    node->instantiated = 1;
    unsigned count = children.size();
    unsigned i = 0;
    if (count > 0) {
        do {
            ObjectNodeBlueprint* child = children[i];
            ObjectNode* sub = child->Instantiate(arenaCursor, a, owner, b, c, d);
            if (sub != 0) {
                node->AddChild(sub);
            }
            ++i;
        } while (i < count);
    }
    return node;
}

// From src/Rendering/0x005B08E0_GraphicsStructures_ObjectNodeBoneBlueprint_GetMemoryFootprint.cpp
// FUNCTION: 0x005B08E0
void GraphicsStructures::ObjectNodeBoneBlueprint::GetMemoryFootprint(int* a, int* b)
{
    int* pa = a;
    int* pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x200;
    ObjectNodeBlueprint::GetMemoryFootprint((int*)&a, (int*)&b);
    *pa += (int)a;
    *pb += (int)b;
}

// From src/Rendering/0x005B0C70_GraphicsStructures_ObjectNodeWeapontrail_RenderPasses.cpp
// FUNCTION: 0x005B0C70
void GraphicsStructures::IRenderableNodeStandIn::RenderPasses(void* ctx, unsigned a, unsigned b)
{
    if (unk40 != 0 || unk42 != 0) {
        char* base = (char*)this;
        ObjectNode* node = (ObjectNode*)(base - 0x180);
        ((RenderPassSupport::MaterialObjectInstance*)*(void**)(base - 0x30))->RenderPasses(node->GetDrawBatch(), ctx, 1, a, b);
    }
}

// From src/Rendering/0x005B1E80_GraphicsStructures_ObjectNodeTerrainBlueprint_GetNodeSize.cpp
// FUNCTION: 0x005B1E80
int GraphicsStructures::ObjectNodeTerrainBlueprint::GetNodeSize()
{
    return 1136;
}

// From src/Rendering/0x005B1F50_GraphicsStructures_ObjectNodeTerrain_GetMemoryFootprint.cpp
// FUNCTION: 0x005B1F50
void ObjectNodeTerrain::GetMemoryFootprint(unsigned int* size, unsigned int* shared)
{
    unsigned int* s = size;
    unsigned int* h = shared;
    *s = 0;
    *h = 0;
    *s = *s + 0x470;
    unsigned int a, b;
    if (unk160 != 0) {
        (*(VisObj* volatile*)&unk160)->imf.GetMemoryFootprint(&a, &b);
        *s = *s + a;
        *h = *h + b;
    }
    reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this) - 0xC)->ObjectNode::GetMemoryFootprint(reinterpret_cast<int*>(&a), reinterpret_cast<int*>(&b));
    *s = *s + a;
    *h = *h + b;
}

}

// From src/Rendering/0x005B1FD0_GraphicsStructures_IObjectNodeTerrain_IObjectNodeTerrain.cpp
// FUNCTION: 0x005B1FD0
GraphicsStructures::IObjectNodeTerrain::~IObjectNodeTerrain() {}
