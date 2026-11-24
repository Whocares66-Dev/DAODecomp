#include <string.h>
#include "StdWString.h"
#include "GraphicsStructures/SplatObject.h"
#include "Math/VectorUA4f.h"

// These headers carry independent partial definitions of the same interfaces.
#define wstring MaterialManagerString
#include "Graphics/MaterialObjectManager.h"
#undef wstring

// The shared ObjectNode is complete. Its embedded emitter and blueprint
// declarations only describe the prefix used by ObjectNode's own methods.
#define wstring ObjectNodeString
#define ObjectNodeBlueprint ObjectNodeBlueprintPrefix
#define ObjectNodeEmitterBlueprint ObjectNodeEmitterBlueprintPrefix
#define ObjectNodeEmitter ObjectNodeEmitterPrefix
#define ReleaseNodePhysicsActor(p) ReleaseNodePhysicsActor(p); void AddRenderableNode(unsigned); void AddEmitterNode(ObjectNode*)
#define MaterialObjectInstance() MaterialObjectInstance(); void SetParameter(void*, void*, int)
#include "GraphicsStructures/ObjectNode.h"
#undef MaterialObjectInstance
#undef ReleaseNodePhysicsActor
#undef ObjectNodeEmitter
#undef ObjectNodeEmitterBlueprint
#undef ObjectNodeBlueprint
#undef wstring

namespace Graphics {
class IRenderableNode {
public:
    char pad[0x24];
    unsigned int umbraFlags;
    void SyncUmbraProperties(unsigned int a);
};
}

namespace GraphicsStructures {

class ObjectNodeEmitterBlueprint;
class EmitterPhysicsBindRule { public: int pad[9]; };
class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    virtual ObjectNode* Instantiate(char**, void*, Object*, void*, void*, void*) = 0;
    virtual int GetNodeSize() = 0;
    void InitNode(void*, void*, void*, void*);
    char pad4[0xF8 - 4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    char pad108[0x130 - 0x108];
};

class ObjectNodeEmitter : public ObjectNode {
public:
    virtual void InitializeEmitter();
    Graphics::IRenderableNode renderable;
    char pad1A8[0x310 - 0x1A8];
    ObjectNodeEmitterBlueprint* emitterBlueprint;
    char pad314[0x330 - 0x314];
    unsigned short flags330;
    unsigned char unk332;                                 // 0x332
    char p333[1];
    int unk334;
    int unk338;
    float f33C;
    float f340;
    float f344;
    float f348;
    float f34C;
    float f350;
    char p354[4];
    float f358;
    float f35C;
    float f360;
    char p364[4];
    float f368;
    float f36C;
    float f370;
    float f374;
    float f378;
    float f37C;
    char p380[0x10];
    float f390;
    float f394;
    float spawnCarry;
    int unk39C;
    int unk3A0;
    int unk3A4;
    int unk3A8;
    float f3AC;
    float f3B0;
    char p3B4[0xC];
    __m128 unk3C0;                                      // 0x3C0 (movaps copy)
    char p3D0[0x10];
    float f3E0;
    float f3E4;
    char p3E8[0x2C];
    int unk414;                                           // 0x414
    char p418[0xC0];
    SplatObject* splat;                                   // 0x4D8
    char p4DC[0x14];
    int unk4F0;                                           // 0x4F0
};

class ObjectNodeEmitterBlueprint : public ObjectNodeBlueprint {
public:
    static ObjectNodeEmitter* ConstructLinkedPhysicsSpriteNode(void*, Object*, ObjectNodeEmitterBlueprint*);
    static ObjectNodeEmitter* ConstructPhysicsSpriteNode(void*, Object*, ObjectNodeEmitterBlueprint*);
    ObjectNode* CreatePhysicsEmitter(char**, void*, Object*, void*, void*, void*);
    unsigned short flags130;
    unsigned char field132;                               // 0x132
    char p133[1];
    ECBase::ECString materialName;                                           // 0x134
    char pad150[0x16C - 0x150];
    int i16C;
    int i170;
    int i174;
    float f178;
    float f17C;
    float f180;
    float f184;
    float f188;
    float f18C;
    float f190;
    char p194[4];
    float f198;
    char p19C[8];
    float f1A4;
    float f1A8;
    char p1AC[4];
    __m128 unk1B0;                                      // 0x1B0
    float f1C0;
    float f1C4;
    char p1C8[8];
    float f1D0;
    char p1D4[0x10];
    int i1E4;
    int i1E8;
    int i1EC;
    int i1F0;
    float f1F4;
    float f1F8;
    char p1FC[4];
    unsigned char f200;
    unsigned char f201;
    unsigned char f202;
    char p203[0xD];
    float f210;
    char p214[4];
    int i218;
    int i21C;
    char p220[8];
    unsigned char f228;
    unsigned char f229;
    unsigned char f22A;
    char p22B[9];
    int i234;
    char p238[0x28];
    int i260;
    char p264[0x10];
    EmitterPhysicsBindRule* physFirst;                    // 0x274
    EmitterPhysicsBindRule* physLast;                     // 0x278
    char p27C[4];
    float f280;
    float f284;
    char p288[0x1C];
    float f2A4;
    float f2A8;
    char p2AC[8];
    unsigned char f2B4;                                   // 0x2B4
    char p2B5[3];
    int i2B8;                                             // 0x2B8
};

}

// The parameter name is a literal: a temporary bound to the reference, whose address the call takes (no /GS buffer).
__forceinline ECBase::ECString* ParameterName(const ECBase::ECString& s) { return const_cast<ECBase::ECString*>(&s); }

// FUNCTION: 0x00560E10
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeEmitterBlueprint::CreatePhysicsEmitter(char** cursor, void* a2, Object* owner, void* a4, void* a5, void* a6)
{
    static int s_splatGridDimension = 5;
    unsigned int count;
    ObjectNodeEmitter* node;
    if ((flags130 & 0x20) != 0) {
        node = ConstructLinkedPhysicsSpriteNode(*cursor, owner, this);
    } else {
        node = ConstructPhysicsSpriteNode(*cursor, owner, this);
    }
    int size = GetNodeSize();
    *cursor += size;
    node->emitterBlueprint = this;
    node->unk414 = i174;
    memcpy(&node->flags330, &flags130, 3);
    node->spawnCarry = 0.0f;
    node->f33C = f178;
    node->f340 = f17C;
    node->f344 = f180;
    node->f348 = f184;
    node->f34C = f18C;
    node->f350 = f190;
    node->f358 = f198;
    node->f35C = f1A4;
    node->f360 = f1A8;
    node->f36C = f1C0;
    node->f370 = f1C4;
    node->f374 = 0.0f;
    node->f378 = 0.0f;
    node->f37C = f1D0;
    node->f368 = f188;
    Math::Vector4f frameAlign;
    node->unk3C0 = unk1B0;
    node->unk334 = i16C;
    node->unk338 = i170;
    node->f390 = f280;
    node->f394 = f284;
    node->unk39C = i1E4;
    node->unk3A0 = i1E8;
    node->unk3A4 = i1EC;
    node->unk3A8 = i1F0;
    node->f3AC = f1F4;
    node->f3B0 = f1F8;
    node->f3E0 = f2A4;
    node->f3E4 = f2A8;
    node->unk4F0 = i2B8;
    if (f2B4 == 1) {
        Graphics::IRenderableNode& renderable = node->renderable;
        unsigned int old = renderable.umbraFlags;
        renderable.umbraFlags |= 0x40000;
        if (renderable.umbraFlags != old)
            renderable.SyncUmbraProperties(old);
    }
    node->InitializeEmitter();
    Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
    if (node->materialInstance != 0) {
        delete node->materialInstance;
    }
    node->materialInstance = (Graphics::MaterialObjectInstance*)mgr->CreateInstance(&materialName);
    if (f200 != 0) {
        int w = f202;
        int h = f201;
        Math::VectorUA4f vec(w, h, h * w, 0.0f);
        node->materialInstance->SetParameter(ParameterName(L"mml_vContactSheetParams"), &vec, 0);
    }
    if (f210 > 0.0f) {
        node->splat = new SplatObject((int)&i234, i218, i21C, s_splatGridDimension, &i260);
        if (f228 != 0) {
            int w = f22A;
            int h = f229;
            Math::VectorUA4f vec(w, h, h * w, 0.0f);
            static_cast<Graphics::MaterialObjectInstance*>(node->splat->materialInstance)->SetParameter(ParameterName(L"mml_vContactSheetParams"), &vec, 0);
        }
    }
    InitNode(owner, a2, node, a6);
    count = children.size();
    unsigned int i = 0;
    _ReadWriteBarrier();
    while (i < count) {
        ObjectNodeBlueprint* bp = children[i];
        ObjectNode* child = bp->Instantiate(cursor, a2, owner, a4, a5, a6);
        if (child != 0) {
            node->AddChild(child);
        }
        ++i;
    }
    owner->AddRenderableNode((unsigned)&node->renderable);
    owner->AddEmitterNode(node);
    unsigned rules = physFirst ? unsigned(physLast - physFirst) : 0;
    if (rules > 0) {
        *((unsigned char*)owner + 0xF0) = 1;
    }
    return node;
}
