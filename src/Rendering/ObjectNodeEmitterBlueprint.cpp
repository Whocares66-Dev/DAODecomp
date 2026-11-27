#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/Object.h"
#include "Graphics/MaterialObjectManager.h"
#include "Math/VectorUA4f.h"
#include <string.h>
#include "dao_vc8_intrin.h"
#include "GraphicsStructures/SpawnVolume.h"

#pragma intrinsic(_ReadWriteBarrier)

__forceinline ECBase::ECString* ParameterName(const ECBase::ECString& s) { return const_cast<ECBase::ECString*>(&s); }

template<> inline __declspec(noinline) void std::vector<void*>::_Tidy() throw()
{
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}

template<> inline __declspec(noinline) void std::vector<GraphicsStructures::EmitterPhysicsBindRule>::_Tidy()
{
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}

namespace GraphicsStructures {
class ParticleModel {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot30();
    virtual void vslot31();
    virtual void vslot32();
    virtual void vslot33();
    virtual void vslot34();
    virtual void vslot35();
    virtual void vslot36();
    virtual void vslot37();
    virtual void vslot38();
    virtual void vslot39();
    virtual void vslot40();
    virtual void vslot41();
    virtual void vslot42();
    virtual void vslot43();
    virtual void vslot44();
    virtual void vslot45();
    virtual void vslot46();
    virtual void vslot47();
    virtual void vslot48();
    virtual void vslot49();
    virtual void vslot50();
    virtual void vslot51();
    virtual void vslot52();
    virtual void vslot53();
    virtual void vslot54();
    virtual void vslot55();
    virtual void vslot56();
    virtual void vslot57();
    virtual void vslot58();
    virtual void vslot59();
    virtual void vslot60();
    virtual void vslot61();
    virtual void vslot62();
    virtual void vslot63();
    virtual void vslot64();
    virtual void vslot65();
    virtual void vslot66();
    virtual void vslot67();
    virtual void vslot68();
    virtual void vslot69();
    virtual void vslot70();
    virtual void vslot71();
    virtual void vslot72();
    virtual void vslot73();
    virtual void vslot74();
    virtual void vslot75();
    virtual void vslot76();
    virtual void vslot77();
    virtual void vslot78();
    virtual void vslot79();
    virtual void vslot80();
    virtual void vslot81();
    virtual void vslot82();
    virtual void vslot83();
    virtual void vslot84();
    virtual void vslot85();
    virtual void vslot86();
    virtual void vslot87();
    virtual void vslot88();
    virtual void CollectResourceFootprint(void* context);
};
}


namespace GraphicsStructures {
class EmitterContext {
public:
    int pad0[9];
    int field24;
};
}


// FUNCTION: 0x00560010
void GraphicsStructures::ObjectNodeEmitterBlueprint::SampleSpawnVolume(void* outPosition, void* outNormal)
{
    unsigned char bVar1 = flags131;
    reinterpret_cast<void (__thiscall *)(SpawnVolume*, void*, void*, bool, bool, bool)>((*reinterpret_cast<void***>(spawnVolume))[2])(spawnVolume, outPosition, outNormal, (flags130 >> 7) != 0, (bVar1 & 1) != 0, ((bVar1 >> 4) & 1) != 0);
}

// FUNCTION: 0x005603B0
void GraphicsStructures::ObjectNodeEmitterBlueprint::CollectResourceFootprint(void* context)
{
    EmitterContext* ctx = (EmitterContext*)context;
    int saved = ctx->field24;
    ctx->field24 = 4;
    if (meshParticleModel) {
        meshParticleModel->CollectResourceFootprint(context);
    }
    ctx->field24 = saved;
}

// FUNCTION: 0x005609E0
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeEmitterBlueprint::CreateStandardEmitter(char** cursor, void* a2, Object* owner, void* a4, void* a5, void* a6)
{
    ObjectNodeEmitter* node = (ObjectNodeEmitter*)(
        meshParticleModel != 0 ? ConstructMeshNode(**(char** volatile*)&cursor, *(Object* volatile*)&owner, this) :
        (flags130 & 0x20) != 0 ? ConstructLinkedSpriteNode(**(char** volatile*)&cursor, *(Object* volatile*)&owner, this) :
        ConstructSpriteNode(**(char** volatile*)&cursor, *(Object* volatile*)&owner, this));
    int size = GetNodeSize();
    **(char** volatile*)&cursor += size;
    node->emitterBlueprint = this;
    memcpy(&node->params.flags0, &flags130, 3);
    node->params.unk68 = 0.0;
    node->unk414 = i174;
    node->params.unk0C = f178;
    node->params.unk10 = unk17C;
    node->params.unk14 = unk180;
    node->params.unk18 = unk184;
    node->params.unk1C = unk18C;
    node->params.unk20 = f190;
    node->params.unk24 = unk194;
    node->params.unk28 = unk198;
    node->params.v90.v = unk1B0;
    node->params.unk2C = unk1A4;
    node->params.unk30 = unk1A8;
    node->params.unk34 = unk1AC;
    node->params.unk3C = unk1C0;
    node->params.unk40 = unk1C4;
    node->params.unk44 = unk1C8;
    node->params.unk48 = unk1CC;
    node->params.unk4C = unk1D0;
    node->params.unk38 = unk188;
    node->params.unk04 = unk16C;
    node->params.unk08 = unk170;
    node->params.unk60 = unk280;
    node->params.unk64 = unk284;
    int* colour = (int*)&node->params.unk6C;
    colour[0] = unk1E4;
    colour[1] = unk1E8;
    colour[2] = unk1EC;
    colour[3] = unk1F0;
    node->params.unk7C = unk1F4;
    node->params.unk80 = unk1F8;
    node->params.vC0.v = unk2E0;
    node->params.vD0.v = unk2D0;
    node->index = i2B8;
    if (f2B4 == 1) {
        Graphics::IRenderableNode* r = node;
        unsigned int v = r->flags;
        r->flags = v | 0x40000;
        if ((v | 0x40000) != v) {
            r->SyncUmbraProperties(v);
        }
    }
    Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
    delete node->materialInstance;
    Graphics::MaterialObjectInstance* inst = (Graphics::MaterialObjectInstance*)mgr->CreateInstance(&materialName);
    node->materialInstance = inst;
    if (inst != 0 && unk200 != 0) {
        int b202 = unk202;
        int b201 = unk201;
        Math::VectorUA4f vStack((float)b202, (float)b201, (float)((double)b201 * (double)b202), 0.0);
        node->materialInstance->SetParameter(ParameterName(L"mml_vContactSheetParams"), &vStack, 0);
    }
    node->InitializeDrawBatch();
    InitNode(*(Object* volatile*)&owner, a2, node, a6);
    unsigned int count = children.size();
    for (unsigned int i = 0; i < count; ++i) {
        ObjectNodeBlueprint* bp = children[i];
        _ReadWriteBarrier();
        GraphicsStructures::ObjectNode* child = bp->Instantiate(cursor, a2, owner, (Object*)a4, (ObjectBlueprint*)a5, (int*)a6);
        if (child != 0) {
            node->AddChild(child);
        }
    }
    Object* obj = *(Object* volatile*)&owner;
    obj->AddRenderableNode(static_cast<Graphics::IRenderableNode*>(node));
    obj->AddEmitterNode(node);
    EmitterPhysicsBindRule* first = physicsBindRules.RawFirst();
    if (first != 0) {
        int bytes = (int)physicsBindRules.RawLast() - (int)first;
        if (bytes / 36 != 0) {
            reinterpret_cast<unsigned char*>(obj)[0xF0] = 1;
        }
    }
    return node;
}

// From src/Rendering/0x00561980_GraphicsStructures_ObjectNodeEmitterBlueprint_ObjectNodeEmitterBlueprint.cpp
// FUNCTION: 0x00561980
GraphicsStructures::ObjectNodeEmitterBlueprint::~ObjectNodeEmitterBlueprint()
{
    if (spawnVolume)
        delete spawnVolume;
}
