#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/SplatObject.h"
#include "GraphicsStructures/SplatObjectVertexPool.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/ParticleVertexPool.h"
#include "Graphics/MaterialObjectInstance.h"
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/EmitterRenderData.h"

typedef StringMap<Math::VectorUA4f, ECBase::ECString> UserParamMap;

namespace GraphicsStructures
{
struct __declspec(align(16)) Vector3 {
    float x, y, z, w;
    Vector3()
        : x(0)
        , y(0)
        , z(0)
    {
    }
    static __forceinline Vector3& Zero()
    {
        static Vector3 s_vector;
        return s_vector;
    }
};
}

namespace GraphicsStructures
{
__forceinline bool IsExpired(const Splat& splat)
{
    if (splat.age < 0.0f)
        return true;
    return splat.inverseLife * splat.age >= 1.0;
}
}

// Preserve the executable's out-of-line library calls.
template <> std::basic_string<wchar_t>::~basic_string();
inline Math::Sphere::~Sphere() { }
inline Math::CollisionObject::~CollisionObject() { }

// From src/Rendering/0x0053DAD0_GraphicsStructures_ObjectNodeEmitter_GetExportValue.cpp
// FUNCTION: 0x0053DAD0
void* GraphicsStructures::ObjectNodeEmitter::GetExportValue(int tag, unsigned char* isObjectLevel)
{
    if (isObjectLevel != 0) {
        *isObjectLevel = 0;
    }
    switch (tag) {
    case 6:
        return &this->params.unk14;
    case 7:
        return &this->params.unk18;
    case 8:
        return &this->params.unk0C;
    case 9:
        return &this->params.unk10;
    case 10:
        return &this->params.unk1C;
    case 11:
        return &this->params.unk20;
    case 12:
        return &this->params.unk24;
    case 13:
        return &this->params.unk28;
    case 14:
        return &this->params.unk2C;
    case 15:
        return &this->params.unk30;
    case 0x1f:
        return &this->params.unk34;
    case 16:
        return &this->params.unk3C;
    case 17:
        return &this->params.unk40;
    case 18:
        return &this->params.unk44;
    case 19:
        return &this->params.unk48;
    case 20:
        return &this->params.unk4C;
    case 21:
        return &this->params.unk38;
    case 22:
        return &this->params.unk60;
    case 23:
        return &this->params.unk64;
    case 0x1c:
        return &this->params.unk6C;
    case 0x1d:
        return &this->params.unk7C;
    case 0x1e:
        return &this->params.unk80;
    case 0x20:
        return &this->params.v90.v;
    case 0x25:
        if (this->splatObject != 0) {
            return &this->splatObject->colourMultiplier[0];
        }
        return 0;
    default:
        return ObjectNode::GetExportValue(tag, isObjectLevel);
    }
}

// From src/Rendering/0x0053DC90_GraphicsStructures_ObjectNodeEmitter_UnlockSplatBuffer.cpp
// FUNCTION: 0x0053DC90
bool GraphicsStructures::ObjectNodeEmitter::UnlockSplatBuffer()
{
    return splatObject->vertexPool->Unlock();
}

// From src/Rendering/0x0053DCB0_GraphicsStructures_ObjectNodeEmitter_FadeOut.cpp
// FUNCTION: 0x0053DCB0
void GraphicsStructures::ObjectNodeEmitter::FadeOut()
{
    if (distanceFade > 0.0f) {
        distanceFadeDirection = -1.0f;
    }
}

// From src/Rendering/0x0053DCD0_GraphicsStructures_ObjectNodeEmitter_FadeIn.cpp
// FUNCTION: 0x0053DCD0
void GraphicsStructures::ObjectNodeEmitter::FadeIn()
{
    if (distanceFade < 1.0f) {
        distanceFadeDirection = 1.0f;
    }
}

// From src/Rendering/0x0053EB80_GraphicsStructures_ObjectNodeEmitter_CollectResourceFootprint.cpp
// FUNCTION: 0x0053EB80
void GraphicsStructures::ObjectNodeEmitter::CollectResourceFootprint(void* context)
{
    int* ctx = static_cast<int*>(context);
    int saved = ctx[9];
    ctx[9] = 4;
    ObjectNode::CollectResourceFootprint(context);
    if (emitterBlueprint) {
        typedef void(__thiscall * CollectFootprint)(ObjectNodeEmitterBlueprint*, void*);
        CollectFootprint* methods = *reinterpret_cast<CollectFootprint**>(emitterBlueprint);
        methods[11](emitterBlueprint, context);
    }
    ctx[9] = saved;
}

// From src/Rendering/0x0053EBC0_GraphicsStructures_ObjectNodeEmitter_BuildUpdateContext.cpp
// FUNCTION: 0x0053EBC0
void GraphicsStructures::ObjectNodeEmitter::BuildUpdateContext(
    void* outContext, const float* v0, const float* v1, const float* v2, const float* v3)
{
    float* o = (float*)outContext;
    *(__m128*)(o + 4) = *(const __m128*)v1;
    *(__m128*)(o + 12) = *(const __m128*)v3;
    *(__m128*)(o + 8) = *(const __m128*)v2;
    *(__m128*)o = *(const __m128*)v0;
    if (params.unk08 != 0 && (params.flags1 & 8) == 0) {
        *((unsigned char*)outContext + 0x40) = 1;
        *(__m128*)((char*)outContext + 0x50) = inheritPosition.v;
        *(__m128*)((char*)outContext + 0x60) = previousInheritPosition.v;
        o[0x70 / 4] = inheritRotation.x;
        o[0x74 / 4] = inheritRotation.y;
        o[0x78 / 4] = inheritRotation.z;
        o[0x7c / 4] = inheritRotation.w;
        o[0x80 / 4] = previousInheritRotationConjugate.x;
        o[0x84 / 4] = previousInheritRotationConjugate.y;
        o[0x88 / 4] = previousInheritRotationConjugate.z;
        o[0x8c / 4] = previousInheritRotationConjugate.w;
        return;
    }
    *((unsigned char*)outContext + 0x40) = 0;
}

// From src/Rendering/0x0053EE60_GraphicsStructures_ObjectNodeEmitter_SubmitSplats.cpp
// FUNCTION: 0x0053EE60
void GraphicsStructures::ObjectNodeEmitter::SubmitSplats(void* drawContext)
{
    SplatObject* splats = splatObject;
    if (splats != 0 && splats->arr.size != 0) {
        // +0 is the MaterialObjectManager::CreateInstance result (SplatObject::SplatObject 0x00541C49)
        static_cast<Graphics::MaterialObjectInstance*>(splats->materialInstance)
            ->Render(splats->unk4, drawContext, (void*)1);
    }
}

// From src/Rendering/0x0053EE90_GraphicsStructures_ObjectNodeEmitter_GetUserParamName.cpp
// FUNCTION: 0x0053EE90
void GraphicsStructures::ObjectNodeEmitter::GetUserParamName(void* out)
{
    *static_cast<ECBase::ECString*>(out) = emitterBlueprint->wsD;
}

// From src/Rendering/0x0053EEB0_GraphicsStructures_ObjectNodeEmitter_LoadLiveParametersFromBlueprint.cpp
// FUNCTION: 0x0053EEB0
void GraphicsStructures::ObjectNodeEmitter::LoadLiveParametersFromBlueprint()
{
    unsigned char* dst = (unsigned char*)&this->params;
    memset(dst, 0, 0xe0);
    ObjectNodeEmitterBlueprint* bp = this->emitterBlueprint;
    memcpy(&this->params.flags0, &bp->flags130, 3);
    this->params.unk68 = 0.0f;
    this->params.unk0C = bp->f178;
    this->params.unk10 = bp->unk17C;
    this->params.unk14 = bp->unk180;
    this->params.unk18 = bp->unk184;
    this->params.unk1C = bp->unk18C;
    this->params.unk20 = bp->f190;
    this->params.unk24 = bp->unk194;
    this->params.unk28 = bp->unk198;
    __m128* p3C0 = (__m128*)&this->params.v90.v;
    *p3C0 = bp->unk1B0;
    bp = this->emitterBlueprint;
    this->params.unk2C = bp->unk1A4;
    this->params.unk30 = bp->unk1A8;
    this->params.unk34 = bp->unk1AC;
    this->params.unk3C = bp->unk1C0;
    this->params.unk40 = bp->unk1C4;
    this->params.unk44 = bp->unk1C8;
    this->params.unk48 = bp->unk1CC;
    this->params.unk4C = bp->unk1D0;
    this->params.unk38 = bp->unk188;
    this->params.unk04 = bp->unk16C;
    this->params.unk08 = bp->unk170;
    this->params.unk60 = bp->unk280;
    this->params.unk64 = bp->unk284;
    int* p39C = (int*)&this->params.unk6C;
    p39C[0] = bp->unk1E4;
    p39C[1] = bp->unk1E8;
    p39C[2] = bp->unk1EC;
    p39C[3] = bp->unk1F0;
    bp = this->emitterBlueprint;
    this->params.unk7C = bp->unk1F4;
    this->params.unk80 = bp->unk1F8;
    __m128* p3F0 = (__m128*)&this->params.vC0.v;
    *p3F0 = bp->unk2E0;
    bp = this->emitterBlueprint;
    this->params.vD0.v = bp->unk2D0;
}

// From src/Rendering/0x0053F070_GraphicsStructures_ObjectNodeEmitter_UpdateDistanceFade.cpp
// FUNCTION: 0x0053F070
void GraphicsStructures::ObjectNodeEmitter::UpdateDistanceFade(float dt)
{
    if (distanceFadeDirection > 0.0f) {
        Graphics::IRenderableNode* node = static_cast<Graphics::IRenderableNode*>(this);
        unsigned int flags = node->flags;
        unsigned int cleared = flags & 0xfffffbffu;
        node->flags = cleared;
        if (cleared != flags) {
            node->SyncUmbraProperties(flags);
        }
        if (distanceFade < 1.0f) {
            distanceFade = dt + distanceFade;
        }
        if (distanceFade >= 1.0f) {
            distanceFadeDirection = 0.0f;
            distanceFade = 1.0f;
        }
    } else {
        if (distanceFadeDirection < 0.0f) {
            if (distanceFade > 0.0f) {
                distanceFade = distanceFade - dt;
            }
            if (!(distanceFade <= 0.0f)) {
                return;
            }
            distanceFadeDirection = 0.0f;
            Graphics::IRenderableNode* node = static_cast<Graphics::IRenderableNode*>(this);
            distanceFade = 0.0f;
            unsigned int flags = node->flags;
            unsigned int set = flags | 0x400u;
            node->flags = set;
            if (set != flags) {
                node->SyncUmbraProperties(flags);
            }
        }
    }
}

// From src/Rendering/0x005413E0_GraphicsStructures_ObjectNodeEmitter_SetUserParameters.cpp
// FUNCTION: 0x005413E0
void GraphicsStructures::ObjectNodeEmitter::SetUserParameters(void* userParameterMap)
{
    ECBase::ECString key;
    ECBase::ECString* src = &emitterBlueprint->wsD;
    key = *src;
    if (key.length() > 0) {
        UserParamMap* m = static_cast<UserParamMap*>(userParameterMap);
        UserParamMap::ConstCursor copy = m->FUN_004C5BF0(key);
        if (copy.second) {
            Graphics::MaterialObjectInstance* instance = materialInstance;
            if (!instance)
                return;
            materialInstance->SetParameter(L"mml_vUserColorMultiplier", m->GetValueOrDefault(copy), false);
        }
    }
}

// From src/Rendering/0x00541610_GraphicsStructures_ObjectNodeEmitter_GetOwnerObject.cpp
// FUNCTION: 0x00541610
Graphics::IBaseObject* GraphicsStructures::ObjectNodeEmitter::GetOwnerObject()
{
    return owner;
}

// From src/Rendering/0x00540300_GraphicsStructures_ObjectNodeEmitter_UpdateParentTransform.cpp
// FUNCTION: 0x00540300
void GraphicsStructures::ObjectNodeEmitter::UpdateParentTransform()
{
    ObjectNode* parent = 0;
    Object* node = this->owner;
    unsigned size;
    bool found;
    do {
        ECBase::ECDynArray<Dependency*>* deps = &node->dependencies;
        unsigned i = 0;
        size = deps->size();
        found = false;
        do {
            if (i >= size)
                break;
            Dependency* dep = (*deps)[i];
            if (dep && dep->IsObjectAttachment() && dep->targetNode) {
                parent = dep->targetNode;
                node = parent->owner;
                found = true;
            }
            ++i;
        } while (found != true);
    } while (found == true);
    if (parent != 0) {
        parent->GetWorldTranslationXYZ(&inheritPosition.x);
        parent->GetWorldRotation(&inheritRotation.x);
    } else {
        *(__m128*)&inheritPosition = *(__m128*)&Vector3::Zero();
        const Math::VectorUA4f& u = *Math::VectorUA4f::UnitW();
        inheritRotation.x = u.x;
        inheritRotation.y = u.y;
        inheritRotation.z = u.z;
        inheritRotation.w = u.w;
    }
}

// From src/Rendering/0x005411B0_GraphicsStructures_ObjectNodeEmitter_UpdateSplats.cpp
// FUNCTION: 0x005411B0
void GraphicsStructures::ObjectNodeEmitter::UpdateSplats(float dt)
{
    if (!splatObject)
        return;

    float delta = 0.0f;
    float lastFrame = 1.0f;
    unsigned int count = splatObject->arr.size;
    unsigned char holdLastFrame = 0;
    if (count > 0) {
        const ObjectNodeEmitterBlueprint* blueprint = emitterBlueprint;
        if (blueprint->splat.flip.flag0) {
            holdLastFrame = blueprint->splat.flip.flag8;
            unsigned int numFrames
                = (unsigned int)blueprint->splat.flip.flag2 * (unsigned int)blueprint->splat.flip.flag1;
            float frames = (float)numFrames;
            delta = blueprint->splat.flip.unk4 * dt / frames;
            lastFrame = frames / (float)(numFrames + 1);
        }

        unsigned int i = 0;
        while (i < count) {
            Splat* splat = &splatObject->arr[i];
            if (splat->age >= 0.0f)
                splat->age = static_cast<volatile float&>(splat->age) + dt;

            if (IsExpired(*splat)) {
                splatObject->vertexPool->ReleaseSlot(splat->poolSlot);
                RemoveAt(i, &splatObject->arr);
                --i;
                --count;
            } else {
                if (holdLastFrame && float(static_cast<volatile float&>(splat->unk30) + delta) >= 1.0f)
                    splat->unk30 = lastFrame;
                else
                    splat->unk30 = splat->unk30 + static_cast<volatile float&>(delta);
            }
            ++i;
        }
    }
}

// From src/Rendering/0x005414E0_GraphicsStructures_ObjectNodeEmitter_ObjectNodeEmitter.cpp
// FUNCTION: 0x005414E0
GraphicsStructures::ObjectNodeEmitter::~ObjectNodeEmitter()
{
    if (updateTask)
        delete updateTask;
    if (splatObject)
        delete reinterpret_cast<EmitterRenderData*>(splatObject);
}
