#include "GraphicsStructures/ConstructCrustObjectTask.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/ThreadManager.h"
#include "ECBase/ECString.h"
#include "Stub.h"

namespace ECMemory
{
unsigned int GetCurrentPoolId();
}

// From src/Rendering/0x005733C0_GraphicsStructures_GraphicsStructuresManager_CreateCrustObject.cpp
// FUNCTION: 0x005733C0
void *GraphicsStructures::GraphicsStructuresManager::CreateCrustObject(void *name, void *name2, int a3, int a4, int a5,
                                                                       int a6)
{
    Graphics::IBaseObject *target = reinterpret_cast<Graphics::IBaseObject *>(a3);
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId)
    {
        static Multithreading::Event s_doneEvent(0, 0);
        static ConstructCrustObjectTask s_task;
        s_doneEvent.Reset();
        s_task.SetParameters(&s_doneEvent, *static_cast<const ECBase::ECString *>(name),
                             *static_cast<const ECBase::ECString *>(name2), target, Stub::ReturnMaxInt(),
                             ECMemory::GetCurrentPoolId(), a4, a5, a6);
        static_cast<Multithreading::ThreadManager *>(Multithreading::ThreadManager::Get())->QueueTask(&s_task, 0);
        s_doneEvent.Wait(0xffffffff);
        return s_task.unk18;
    }
    return CreateCrustObjectDirect(name, name2, target, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), a4, a5, a6);
}

#include "Gff4/StructReader.h"
#include "Multithreading/SynchSafePointer.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Math/Float4.h"

// The legacy signature uses an opaque global type. The implementation uses the engine class.
class ObjectNode;

namespace GraphicsStructures
{
bool __stdcall ReadNodeBoundingBox(Gff4::StructReader *reader, Multithreading::SynchSafePointer< ::ObjectNode> nodePtr);
}

// From src/Rendering/0x0058D2F0_GraphicsStructures_ReadNodeBoundingBox.cpp
// FUNCTION: 0x0058D2F0
bool __stdcall GraphicsStructures::ReadNodeBoundingBox(Gff4::StructReader *reader,
                                                       Multithreading::SynchSafePointer< ::ObjectNode> nodePtr)
{
    Gff4::StructReader *sr = reader;
    Gff4::TemplateView view;
    Math::Float4 def;
    def.x = 0.0f;
    def.y = 0.0f;
    def.z = 0.0f;
    def.w = 1.0f;
    Math::Vector4f val;
    sr->ReadFloatVector4(&val, ((Gff4::TemplateView *)sr->GetTemplateView(&view))->FindFieldById(0x17a6), &def);
    ObjectNode *node = reinterpret_cast<ObjectNode *>(nodePtr.Get());
    if ((void *)(&node->localRotation) != (void *)&val)
    {
        unsigned *__restrict d = (unsigned *)(&node->localRotation);
        unsigned *s = (unsigned *)&val;
        unsigned a = s[0];
        unsigned b = s[1];
        d[0] = a;
        unsigned c = s[2];
        d[1] = b;
        unsigned e = s[3];
        d[2] = c;
        d[3] = e;
    }
    def.x = 0.0f;
    def.y = 0.0f;
    def.z = 0.0f;
    def.w = 1.0f;
    sr->ReadFloatVector4(&val, ((Gff4::TemplateView *)sr->GetTemplateView(&view))->FindFieldById(0x17a7), &def);
    if ((void *)(&node->faceRotation) != (void *)&val)
    {
        unsigned *__restrict d = (unsigned *)(&node->faceRotation);
        unsigned *s = (unsigned *)&val;
        unsigned a = s[0];
        unsigned b = s[1];
        d[0] = a;
        unsigned c = s[2];
        d[1] = b;
        unsigned e = s[3];
        d[2] = c;
        d[3] = e;
    }
    return true;
}

#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBIBindTarget.h"
#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FBRenderTargetResource.h"

#pragma auto_inline(on)
#include "Renderer/FBIAssignFloat32.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/ShadowMaps.h"
#include "Renderer/ShadowMaps/Partition.h"

namespace Renderer
{
void *__cdecl CreateFrameBufferResource(const wchar_t *, int);
namespace ShadowMaps
{
extern Partition *s_partitions;
extern unsigned s_partitionCount;
extern FrameBufferEffect *s_effect;
FBRenderTargetResource *s_temporaryTarget;
extern int s_mapSize;
int s_mapFormat = 9;
extern PartitionDescription *s_partitionDescriptions;
} // namespace ShadowMaps
} // namespace Renderer

static __forceinline ECBase::ECString *EffectName(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

// From src/Rendering/0x00454510_Renderer_ShadowMaps_CreateBlurFilters.cpp
// FUNCTION: 0x00454510
void Renderer::ShadowMaps::CreateBlurFilters()
{
    static float s_initialBlurWidth = 0.35f;
    if (s_partitions && s_effect && !s_temporaryTarget)
    {
        s_temporaryTarget = (FBRenderTargetResource *)CreateFrameBufferResource(L"ISMTemporaryTarget", 0);
        s_temporaryTarget->width = s_mapSize;
        s_temporaryTarget->height = s_mapSize;
        s_temporaryTarget->SetFormat(s_mapFormat);
        if (s_temporaryTarget->Create())
        {
            s_effect->AddResource(s_temporaryTarget);
            for (unsigned i = 0; i < s_partitionCount; ++i)
            {
                s_partitions[i].blurStage = new FrameBufferStage(L"Filtering stage", 11);
                FrameBufferFilter *h =
                    new FrameBufferFilter(EffectName(L"Horizontal filter"), EffectName(L"GaussianBlur"));
                FrameBufferFilter *v =
                    new FrameBufferFilter(EffectName(L"Vertical filter"), EffectName(L"GaussianBlur"));
                if (!h->enabled || !v->enabled)
                {
                    delete h;
                    delete v;
                    delete s_partitions[i].blurStage;
                    s_partitions[i].blurStage = 0;
                }
                else
                {
                    s_partitions[i].horizontalBlurWidth = new FBIAssignFloat32(h, L"fBlurWidth", s_initialBlurWidth);
                    s_partitions[i].verticalBlurWidth = new FBIAssignFloat32(v, L"fBlurWidth", s_initialBlurWidth);
                    h->SetTextureParameter(EffectName(L"Decal0"), &s_partitions[i].shadowTarget->textureHandle);
                    h->AddInstruction(s_partitions[i].horizontalBlurWidth);
                    h->AddInstruction(new FBIAssignFloat32(
                        h, L"fWindowWidth",
                        static_cast<float>(static_cast<unsigned int>(s_partitionDescriptions[i].mapSize))));
                    h->AddInstruction(new FBIBindTarget((RenderTarget *)s_temporaryTarget, 0, 0));
                    h->AddInstruction(new FBIRunSemantic(h, h->FindSemantic(L"HBlurShadow"), s_temporaryTarget));
                    v->SetTextureParameter(EffectName(L"Decal0"), &s_temporaryTarget->textureHandle);
                    v->AddInstruction(s_partitions[i].verticalBlurWidth);
                    v->AddInstruction(new FBIAssignFloat32(
                        v, L"fWindowHeight",
                        static_cast<float>(static_cast<unsigned int>(s_partitionDescriptions[i].mapSize))));
                    v->AddInstruction(new FBIBindTarget((RenderTarget *)s_partitions[i].shadowTarget, 0, 0));
                    v->AddInstruction(
                        new FBIRunSemantic(v, v->FindSemantic(L"VBlurShadow"), s_partitions[i].shadowTarget));
                    s_partitions[i].blurStage->AddFilter(h);
                    s_partitions[i].blurStage->AddFilter(v);
                    s_effect->AddStage(s_partitions[i].blurStage);
                }
            }
        }
    }
}
