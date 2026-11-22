// Candidate for 0x005609E0 GraphicsStructures::ObjectNodeEmitterBlueprint::CreateStandardEmitter. Check: python tools/daocheck.py <this file>
#include <xmmintrin.h>
#include <string.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();

#include "Math/VectorUA4f.h"

namespace std {
class wstring {
public:
    int pad0, pad1, pad2, pad3, pad4, pad5, pad6;
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class MaterialObjectInstance {
public:
    virtual ~MaterialObjectInstance();
    void SetParameter(void* name, void* value, int byRef);
};

class MaterialObjectManager {
public:
    static MaterialObjectManager* Get();
    void* CreateInstance(void* name);
};

class IRenderableNode {
public:
    char pad0[0x24];
    unsigned int flags24;
    void SyncUmbraProperties(unsigned int old);
};
}

namespace GraphicsStructures {
class Object;
class ObjectNode;
class ObjectNodeEmitterBlueprint;
class ParticleModel;

class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual ObjectNode* Instantiate(char** cursor, void* a2, Object* owner, void* a4, void* a5, void* a6);
    void InitNode(void* owner, void* a, void* node, void* b);
};

class EmitterPhysicsBindRule {
public:
    char pad[0x24];
};

class ObjectNode {
public:
    virtual ~ObjectNode();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    char pad0[0x150 - 0x10];
    Graphics::MaterialObjectInstance* materialInstance;   // +0x150
    char pad1[0x180 - 0x154];
    Graphics::IRenderableNode renderable;                 // +0x180
    char pad2[0x310 - 0x1A8];
    ObjectNodeEmitterBlueprint* blueprint;                                      // +0x310
    char pad3[0x330 - 0x314];
    unsigned short word330;                               // +0x330
    unsigned char byte332;                                // +0x332
    char pad4[0x334 - 0x333];
    int unk334;
    int unk338;
    float unk33C;
    float unk340;
    float unk344;
    float unk348;
    float unk34C;
    float unk350;
    float unk354;
    float unk358;
    float unk35C;
    float unk360;
    float unk364;
    float unk368;
    float unk36C;
    float unk370;
    float unk374;
    float unk378;
    float unk37C;
    char pad5[0x390 - 0x380];
    float unk390;
    float unk394;
    float unk398;
    int unk39C;
    int unk3A0;
    int unk3A4;
    int unk3A8;
    float unk3AC;
    float unk3B0;
    char pad6[0x3C0 - 0x3B4];
    __m128 unk3C0;
    char pad7[0x3F0 - 0x3D0];
    __m128 unk3F0;
    __m128 unk400;
    char pad8[0x414 - 0x410];
    int unk414;
    char pad9[0x4F0 - 0x418];
    int unk4F0;

    void AddChild(ObjectNode* child);
};

class Object {
public:
    char pad0[0xF0];
    unsigned char unkF0;
    void AddRenderableNode(unsigned int nodeInterface);
    void AddEmitterNode(ObjectNode* node);
};

}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int header;
    T* first;
    T* last;
    int capacity;
    static T s_default;
    int Count() { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned i) {
        if (!(i < (unsigned)Count())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    __forceinline T* At(unsigned i) {
        if (first != 0 && i < (unsigned)Count()) return &(*this)[i];
        return &s_default;
    }
};
}

namespace GraphicsStructures {

class ObjectNodeEmitterBlueprint {
public:
    virtual ~ObjectNodeEmitterBlueprint();
    virtual void GetMemoryFootprint(unsigned int* sizeA, unsigned int* sizeB);
    virtual void* CreateNode(char** cursor, void* a2, Object* owner, void* a4, void* a5, void* a6);
    virtual int GetNodeSize();
    char pad0[0xF8 - 0x10];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    char pad1[0x130 - 0x108];
    unsigned char flags130;                               // +0x130
    unsigned char flags131;                               // +0x131
    unsigned char field132;                               // +0x132
    char pad2[0x134 - 0x133];
    std::wstring name134;                                   // +0x134
    char pad3[0x16C - 0x150];
    int unk16C;
    int unk170;
    int unk174;
    float unk178;
    float unk17C;
    float unk180;
    float unk184;
    float unk188;
    float unk18C;
    float unk190;
    float unk194;
    float unk198;
    char pad4[0x1A4 - 0x19C];
    float unk1A4;
    float unk1A8;
    float unk1AC;
    __m128 unk1B0;
    float unk1C0;
    float unk1C4;
    float unk1C8;
    float unk1CC;
    float unk1D0;
    char pad5[0x1E4 - 0x1D4];
    int unk1E4;
    int unk1E8;
    int unk1EC;
    int unk1F0;
    float unk1F4;
    float unk1F8;
    char pad6[0x200 - 0x1FC];
    unsigned char unk200;
    unsigned char unk201;
    unsigned char unk202;
    char pad7[0x274 - 0x203];
    EmitterPhysicsBindRule* physicsFirst;                 // +0x274
    EmitterPhysicsBindRule* physicsLast;                  // +0x278
    char pad8[0x280 - 0x27C];
    float unk280;
    float unk284;
    char pad9[0x2B4 - 0x288];
    unsigned char unk2B4;
    char padA[0x2B8 - 0x2B5];
    int unk2B8;
    char padB[0x2C0 - 0x2BC];
    ParticleModel* meshParticleModel;                              // +0x2C0
    char padC[0x2D0 - 0x2C4];
    __m128 unk2D0;
    __m128 unk2E0;

    static void* ConstructMeshNode(void* memory, void* owner, void* blueprint);
    static void* ConstructLinkedSpriteNode(void* memory, void* owner, void* blueprint);
    static void* ConstructSpriteNode(void* memory, void* owner, void* blueprint);
    ObjectNode* CreateStandardEmitter(char** cursor, void* a2, Object* owner, void* a4, void* a5, void* a6);
};

}

// FUNCTION: 0x005609E0
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeEmitterBlueprint::CreateStandardEmitter(char** cursor, void* a2, Object* owner, void* a4, void* a5, void* a6)
{
    GraphicsStructures::ObjectNode* node = (GraphicsStructures::ObjectNode*)(
        meshParticleModel != 0 ? ConstructMeshNode(**(char** volatile*)&cursor, *(Object* volatile*)&owner, this) :
        (flags130 & 0x20) != 0 ? ConstructLinkedSpriteNode(**(char** volatile*)&cursor, *(Object* volatile*)&owner, this) :
        ConstructSpriteNode(**(char** volatile*)&cursor, *(Object* volatile*)&owner, this));
    int size = GetNodeSize();
    **(char** volatile*)&cursor += size;
    node->blueprint = this;
    memcpy(&node->word330, &flags130, 3);
    node->unk398 = 0.0;
    node->unk414 = unk174;
    node->unk33C = unk178;
    node->unk340 = unk17C;
    node->unk344 = unk180;
    node->unk348 = unk184;
    node->unk34C = unk18C;
    node->unk350 = unk190;
    node->unk354 = unk194;
    node->unk358 = unk198;
    node->unk3C0 = unk1B0;
    node->unk35C = unk1A4;
    node->unk360 = unk1A8;
    node->unk364 = unk1AC;
    node->unk36C = unk1C0;
    node->unk370 = unk1C4;
    node->unk374 = unk1C8;
    node->unk378 = unk1CC;
    node->unk37C = unk1D0;
    node->unk368 = unk188;
    node->unk334 = unk16C;
    node->unk338 = unk170;
    node->unk390 = unk280;
    node->unk394 = unk284;
    node->unk39C = unk1E4;
    node->unk3A0 = unk1E8;
    node->unk3A4 = unk1EC;
    node->unk3A8 = unk1F0;
    node->unk3AC = unk1F4;
    node->unk3B0 = unk1F8;
    node->unk3F0 = unk2E0;
    node->unk400 = unk2D0;
    node->unk4F0 = unk2B8;
    if (unk2B4 == 1) {
        Graphics::IRenderableNode* r = &node->renderable;
        unsigned int v = r->flags24;
        r->flags24 = v | 0x40000;
        if ((v | 0x40000) != v) {
            r->SyncUmbraProperties(v);
        }
    }
    Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
    delete node->materialInstance;
    Graphics::MaterialObjectInstance* inst = (Graphics::MaterialObjectInstance*)mgr->CreateInstance(&name134);
    node->materialInstance = inst;
    if (inst != 0 && unk200 != 0) {
        int b202 = unk202;
        int b201 = unk201;
        Math::VectorUA4f vStack((float)b202, (float)b201, (float)((double)b201 * (double)b202), 0.0);
        std::wstring wStack(L"mml_vContactSheetParams");
        node->materialInstance->SetParameter(&wStack, &vStack, 0);
    }
    node->vf84();
    ((ObjectNodeBlueprint*)this)->InitNode(*(Object* volatile*)&owner, a2, node, a6);
    unsigned int count = children.Count();
    for (unsigned int i = 0; i < count; ++i) {
        ObjectNodeBlueprint* bp = *children.At(i);
        _ReadWriteBarrier();
        GraphicsStructures::ObjectNode* child = (GraphicsStructures::ObjectNode*)bp->Instantiate(cursor, a2, owner, a4, a5, a6);
        if (child != 0) {
            node->AddChild(child);
        }
    }
    Object* obj = *(Object* volatile*)&owner;
    obj->AddRenderableNode((unsigned int)&node->renderable);
    obj->AddEmitterNode(node);
    EmitterPhysicsBindRule* first = physicsFirst;
    if (first != 0) {
        int bytes = (int)physicsLast - (int)first;
        if (bytes / 36 != 0) {
            obj->unkF0 = 1;
        }
    }
    return node;
}

