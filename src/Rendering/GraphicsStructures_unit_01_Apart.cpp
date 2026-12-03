#include "GraphicsStructures/ConstructCrustObjectTask.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/ThreadManager.h"
#include "ECBase/ECString.h"
#include "IntLimits.h"

namespace ECMemory
{
unsigned int GetCurrentPoolId();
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
extern int s_partitionCount;
extern FrameBufferEffect *s_effect;
extern FBRenderTargetResource *s_temporaryTarget;
extern int s_mapSize;
extern int s_mapFormat;
extern PartitionDescription *s_partitionDescriptions;
} // namespace ShadowMaps
} // namespace Renderer

static __forceinline ECBase::ECString *EffectName(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

