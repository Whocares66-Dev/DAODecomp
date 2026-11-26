#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#include "MaterialObjectRef.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "Stub.h"
#include <xstring>
#include <intrin.h>
#include "CreaturePropertyAttribute.h"
#include "GraphicsStructures/ObjectNode.h"

namespace GraphicsStructures {

class VisObj {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void Visit5(void* visitor);
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void Visit14(void* visitor);
};

class ObjectNodeWeapontrail : public ObjectNode {
public:
    int pad180[(0x1b4-0x180)/4];
    VisObj* field1b4;
    VisObj* field1b8;
    void CollectResourceFootprint(void* visitor);
};

}

namespace GraphicsStructures {

}



namespace GraphicsStructures {
class ObjectNodeTerrain {
public:
    void Render(void* ctx);
};
}

namespace GraphicsStructures {

class ObjectNodeCrustBlueprint : public ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* size, int* extra);
};
}

namespace GraphicsStructures {


class ObjectNodeEmitterGroupBlueprint : public ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeEmitterGroupBlueprint();
    void GetMemoryFootprint(int* size, int* extra);
};
}

namespace GraphicsStructures {
class ObjectNodeCloth;

class ClothWind {
public:
    void SetDirection(float* direction);
    void SetStrength(float strength);
    void SetGustIntervalRange(float minimum, float maximum);
    void SetGustDirectionChange(float change, float* axisRatio);
    void SetScaleStrengthByWorldWind(bool enabled);
    void SetUseWorldWindDirection(bool enabled);
    void SetUseWorldWindParameters(bool enabled);
    void Reset();
};


class ClothDescription {
public:
    ~ClothDescription();
    char pad0[0x70];
    unsigned int u70;
    char pad74[4];
    bool b78;
    char pad79[3];
    int i7c;
    char pad80[0x10];
    float f90;
    float f94;
    float f98;
    float f9c;
    float fa0;
    float fa4;
    float fa8;
    float fac;
    float fb0;
    float fb4;
    char padb8[8];
    float fc0;
    char padc4[0xc];
    float fd0;
    bool bd4;
    bool bd5;
    bool bd6;
};

class ObjectNodeCloth {
public:
    ObjectNodeCloth(void* owner, void* blueprint, ...);
    virtual ~ObjectNodeCloth();
    bool SetRestMesh(int unused, void* prototype, bool tearable);
    void SetWindEnabled(bool enabled);
    void SetWindSpace(int space);
    bool CreateMaterialInstance(void* materialName);
};

class ClothSimObject {
public:
    virtual ~ClothSimObject();
};

class ObjectNodeClothBlueprint : public GraphicsStructures::ObjectNodeBlueprint {
public:
    virtual ObjectNode* Instantiate(char** cursor, void* a2, Object* owner, Object* a4, ObjectBlueprint* a5, int* a6);
    ObjectNodeStorage::WideString w130;
    ObjectNodeStorage::WideString w14C;
    ObjectNodeStorage::WideString w168;
    char b184;
    char pad185[3];
    ClothDescription* clothDesc;
    ClothSimObject* sim;
    int i190;
};
}

// From src/Rendering/0x005B0D50_GraphicsStructures_ObjectNodeWeapontrail_CollectResourceFootprint.cpp
// FUNCTION: 0x005B0D50
void GraphicsStructures::ObjectNodeWeapontrail::CollectResourceFootprint(void* visitor)
{
    ObjectNode::CollectResourceFootprint(visitor);
    if (field1b4 != 0) {
        field1b4->Visit5(visitor);
    }
    if (field1b8 != 0) {
        field1b8->Visit5(visitor);
    }
    if (drawBatch != 0) {
        reinterpret_cast<VisObj*>(drawBatch)->Visit14(visitor);
    }
}

// From src/Rendering/0x005B2010_GraphicsStructures_ObjectNodeTerrain_Render.cpp
// FUNCTION: 0x005B2010
void GraphicsStructures::ObjectNodeTerrain::Render(void* ctx)
{
    char* p = (char*)this;
    if (*(int*)(p + 0x2c) == 0)
        return;
    if (!(*(MaterialObjectRef**)(p - 0x30))->IsValid())
        return;
    void** vt = *(void***)(*(MaterialObjectRef**)(p - 0x30));
    typedef void (__thiscall *Slot8Fn)(void* self, void* batch, void* ctx, void* unk);
    ((Slot8Fn)vt[2])(*(MaterialObjectRef**)(p - 0x30), ((ObjectNode*)(p - 0x180))->GetDrawBatch(), ctx, *(void**)(p - 0x28));
}

// From src/Rendering/0x005B2FE0_GraphicsStructures_ObjectNodeCrustBlueprint_GetMemoryFootprint.cpp
// FUNCTION: 0x005B2FE0
void GraphicsStructures::ObjectNodeCrustBlueprint::GetMemoryFootprint(int* size, int* extra)
{
    int* piVar1 = size;
    int* piVar2 = extra;
    int** pa = &size;
    int** pb = &extra;
    *piVar1 = 0;
    *piVar2 = 0;
    *piVar1 += 0x140;
    ObjectNodeBlueprint::GetMemoryFootprint((int*)pa, (int*)pb);
    *piVar1 += (int)size;
    *piVar2 += (int)extra;
}

// From src/Rendering/0x005B3340_GraphicsStructures_ObjectNodeEmitterGroupBlueprint_GetMemoryFootprint.cpp
// FUNCTION: 0x005B3340
void GraphicsStructures::ObjectNodeEmitterGroupBlueprint::GetMemoryFootprint(int* size, int* extra)
{
    int a;
    int b;
    *size = 0;
    *extra = 0;
    *size += 0x150;
    ObjectNodeBlueprint::GetMemoryFootprint(&a, &b);
    *size += a;
    *extra += b;
}

// From src/Rendering/0x005B36C0_GraphicsStructures_ObjectNodeClothBlueprint_Instantiate.cpp
// FUNCTION: 0x005B36C0
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeClothBlueprint::Instantiate(char** cursor, void* a2, Object* owner, Object* a4, ObjectBlueprint* a5, int* a6)
{
    this->i190 = (int)a6;
    if (this->sim == 0) {
        return 0;
    }
    ObjectNodeCloth* node = &((ObjectNodeCloth*)*cursor)->ObjectNodeCloth::ObjectNodeCloth(owner, this);
    *cursor = (char*)*cursor + 0x5c0;
    bool tearable = ((this->clothDesc->u70 >> 12) & 1) != 0;
    if (!node->SetRestMesh((int)a6, this->sim, tearable)) {
        if (node != 0) {
            node->~ObjectNodeCloth();
            *cursor = (char*)*cursor - 0x5c0;
        }
        return 0;
    }
    {
        node->SetWindEnabled(this->clothDesc->b78);
        node->SetWindSpace(this->clothDesc->i7c);
        ClothWind* w = (ClothWind*)((char*)node + 0x4a0);
        w->SetDirection((float*)((char*)this->clothDesc + 0x80));
        Stub* s = (Stub*)w;
        s->SetFloatPair_0x10(this->clothDesc->f90, this->clothDesc->f94);
        w->SetStrength(this->clothDesc->f98);
        s->SetFloatPair_0x1C(this->clothDesc->f9c, this->clothDesc->fa0);
        s->SetFloat2_0x24(this->clothDesc->fa4, this->clothDesc->fa8);
        w->SetGustIntervalRange(this->clothDesc->fac, this->clothDesc->fb0);
        w->SetGustDirectionChange(this->clothDesc->fb4, (float*)((char*)this->clothDesc + 0xc0));
        ((::CreaturePropertyAttribute*)w)->CreaturePropertyAttribute::SetModifier(this->clothDesc->fd0);
        w->SetUseWorldWindDirection(this->clothDesc->bd5);
        w->SetScaleStrengthByWorldWind(this->clothDesc->bd4);
        w->SetUseWorldWindParameters(this->clothDesc->bd6);
        w->Reset();
        *(unsigned char*)((char*)node + 0x3d0) = this->b184;
        node->CreateMaterialInstance(&this->w14C);
        this->InitNode(owner, a2, node, (void*)this->i190);
        unsigned int count = children.size();
        for (unsigned int i = 0; i < count; ++i) {
            ObjectNode* child = children[i]->Instantiate(cursor, a2, owner, a4, a5, (int*)this->i190);
            if (child != 0) {
                ((ObjectNode*)(void*)node)->AddChild(child);
            }
        }
        ((Object*)owner)->AddRenderableNode((Graphics::IRenderableNode*)((char*)node + 0x180));
        return (ObjectNode*)(void*)node;
    }
}
