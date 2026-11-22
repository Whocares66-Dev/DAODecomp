#include <intrin.h>
#include "Graphics/IMemoryFootprint.h"
#include "CreaturePropertyAttribute.h"
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int stand_in[7];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint;
class ObjectNodeCloth;

class ObjectNode {
public:
    void AddChild(ObjectNode* child);
};

class Object {
public:
    void AddRenderableNode(unsigned int nodeInterface);
};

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

class Stub {
public:
    void SetFloatPair_0x10(float a, float b);
    void SetFloatPair_0x1C(float a, float b);
    void SetFloat2_0x24(float a, float b);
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

class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void* Instantiate(void** cursor, void* a2, void* owner, void* a4, void* a5, void* a6);
    virtual unsigned int GetNodeSize();
    void InitNode(void* owner, void* a, void* node, void* b);
    int pad[(0xfc - 4) / 4];
    ObjectNodeBlueprint** childFirst;
    ObjectNodeBlueprint** childLast;
    int pad2[(0x130 - 0x104) / 4];
};

class ObjectNodeClothBlueprint : public GraphicsStructures::ObjectNodeBlueprint {
public:
    ObjectNodeClothBlueprint();
    virtual ~ObjectNodeClothBlueprint();
    virtual void* Instantiate(void** cursor, void* a2, void* owner, void* a4, void* a5, void* a6);
    virtual unsigned int GetNodeSize();
    std::wstring w130;
    std::wstring w14C;
    std::wstring w168;
    char b184;
    char pad185[3];
    ClothDescription* clothDesc;
    ClothSimObject* sim;
    int i190;
};
}

// FUNCTION: 0x005B36C0
void* GraphicsStructures::ObjectNodeClothBlueprint::Instantiate(void** cursor, void* a2, void* owner, void* a4, void* a5, void* a6)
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
        unsigned int i = 0;
        ObjectNodeBlueprint** first = this->childFirst;
        _ReadWriteBarrier();
        if (first == (ObjectNodeBlueprint**)i) {
            a6 = 0;
        } else {
            a6 = (void*)(this->childLast - first);
        }
        _ReadWriteBarrier();
        if (i < (unsigned int)a6) {
            do {
                ObjectNodeBlueprint** pp;
                ObjectNodeBlueprint** f = this->childFirst;
                unsigned n = f ? (unsigned)(this->childLast-f) : 0; if (i < n) { _ReadWriteBarrier(); pp=f+i; } else pp=&ECBase::ECDynArray<ObjectNodeBlueprint*>::s_default;
                ObjectNode* child = (ObjectNode*)(*pp)->Instantiate(cursor, a2, owner, a4, a5, (void*)this->i190);
                if (child != 0) {
                    ((ObjectNode*)(void*)node)->AddChild(child);
                }
                ++i;
            } while (i < (unsigned int)a6);
        }
        ((Object*)owner)->AddRenderableNode((unsigned int)((char*)node + 0x180));
        return node;
    }
}
