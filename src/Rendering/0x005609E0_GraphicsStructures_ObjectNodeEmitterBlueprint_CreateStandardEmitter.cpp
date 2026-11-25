#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/Object.h"
#include "Graphics/MaterialObjectManager.h"
#include "Math/VectorUA4f.h"
#include <string.h>
#include "dao_vc8_intrin.h"

#pragma intrinsic(_ReadWriteBarrier)

// The parameter name is a literal: a temporary bound to the reference, whose address the call takes (no /GS buffer).
__forceinline ECBase::ECString* ParameterName(const ECBase::ECString& s) { return const_cast<ECBase::ECString*>(&s); }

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
    obj->AddRenderableNode((unsigned int)static_cast<Graphics::IRenderableNode*>(node));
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
