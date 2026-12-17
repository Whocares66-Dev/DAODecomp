#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxMemoryAllocationPolicy.h"
#include "OC3Ent/Face/FxObject.h"
#include "OC3Ent/Face/FxRefObject.h"
#include "OC3Ent/Face/FxRefString.h"
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxBone.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include "OC3Ent/Face/FxFaceGraphNodeUserProperty.h"
#include "OC3Ent/Face/FxFaceGraphNodeLink.h"
#include "OC3Ent/Face/FxBonePoseNode.h"
#include "OC3Ent/Face/FxCombinerNode.h"
#include "OC3Ent/Face/FxCurrentTimeNode.h"
#include "OC3Ent/Face/FxDeltaNode.h"
#include "OC3Ent/Face/FxGenericTargetNode.h"
#include "OC3Ent/Face/FxMorphTargetNode.h"
#include "OC3Ent/Face/FxEmotionsWeightNode.h"
#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxAnimCurve.h"
#include "OC3Ent/Face/FxPhonemeMap.h"
#include "FxSDK.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxActorInstance.h"
#include "OC3Ent/Face/FxAnim.h"
#include "OC3Ent/Face/FxAnimSet.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxLinkFn.h"
#include "OC3Ent/Face/FxName.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *g_fxObjectClass;
extern FxClass *g_fxRefObjectClass;
extern FxClass *g_fxRefStringClass;
extern FxClass *g_fxNamedObjectClass;
extern FxClass *g_fxBoneClass;
extern FxClass *g_fxFaceGraphNodeClass;
extern FxClass *g_fxFaceGraphNodeUserPropertyClass;
extern FxClass *g_fxFaceGraphNodeLinkClass;
extern FxClass *g_fxBonePoseNodeClass;
extern FxClass *g_fxCombinerNodeClass;
extern FxClass *g_fxCurrentTimeNodeClass;
extern FxClass *g_fxDeltaNodeClass;
extern FxClass *g_fxGenericTargetNodeClass;
extern FxClass *g_fxMorphTargetNodeClass;
extern FxClass *g_fxEmotionsWeightNodeClass;
extern FxClass *g_fxFaceGraphClass;
extern FxClass *g_fxAnimCurveClass;
extern FxClass *g_fxAnimGroupClass;
extern FxClass *g_fxAnimSetClass;
extern FxClass *g_fxAnimClass;
extern FxClass *g_fxActorClass;
extern FxClass *g_fxActorInstanceClass;
extern FxClass *g_fxPhonemeMapClass;

// FUNCTION: 0x00A09D70
void FxSDKStartup(const FxMemoryAllocationPolicy *policy)
{
    FxSetMemoryAllocationPolicy(policy);
    FxClass::Startup();
    FxName::Startup();
    if (!g_fxObjectClass)
        g_fxObjectClass = FxObject::ConstructClassDesc();
    if (!g_fxRefObjectClass)
        g_fxRefObjectClass = FxRefObject::ConstructClassDesc();
    if (!g_fxRefStringClass)
        g_fxRefStringClass = FxRefString::ConstructClassDesc();
    if (!g_fxNamedObjectClass)
        g_fxNamedObjectClass = FxNamedObject::ConstructClassDesc();
    if (!g_fxBoneClass)
        g_fxBoneClass = FxBone::ConstructClassDesc();
    if (!g_fxFaceGraphNodeClass)
        g_fxFaceGraphNodeClass = FxFaceGraphNode::ConstructClassDesc();
    if (!g_fxFaceGraphNodeUserPropertyClass)
        g_fxFaceGraphNodeUserPropertyClass = FxFaceGraphNodeUserProperty::ConstructClassDesc();
    if (!g_fxFaceGraphNodeLinkClass)
        g_fxFaceGraphNodeLinkClass = FxFaceGraphNodeLink::ConstructClassDesc();
    if (!g_fxBonePoseNodeClass)
        g_fxBonePoseNodeClass = FxBonePoseNode::ConstructClassDesc();
    if (!g_fxCombinerNodeClass)
        g_fxCombinerNodeClass = FxCombinerNode::ConstructClassDesc();
    if (!g_fxCurrentTimeNodeClass)
        g_fxCurrentTimeNodeClass = FxCurrentTimeNode::ConstructClassDesc();
    if (!g_fxDeltaNodeClass)
        g_fxDeltaNodeClass = FxDeltaNode::ConstructClassDesc();
    if (!g_fxGenericTargetNodeClass)
        g_fxGenericTargetNodeClass = FxGenericTargetNode::ConstructClassDesc();
    if (!g_fxMorphTargetNodeClass)
        g_fxMorphTargetNodeClass = FxMorphTargetNode::ConstructClassDesc();
    if (!g_fxEmotionsWeightNodeClass)
        g_fxEmotionsWeightNodeClass = FxEmotionsWeightNode::ConstructClassDesc();
    if (!g_fxFaceGraphClass)
        g_fxFaceGraphClass = FxFaceGraph::ConstructClassDesc();
    if (!g_fxAnimCurveClass)
        g_fxAnimCurveClass = FxAnimCurve::ConstructClassDesc();
    if (!g_fxAnimGroupClass)
        g_fxAnimGroupClass = FUN_00A0D1A0();
    if (!g_fxAnimSetClass)
        g_fxAnimSetClass = FxAnimSet::ConstructClassDesc();
    if (!g_fxAnimClass)
        g_fxAnimClass = FUN_00A0D880();
    if (!g_fxActorClass)
        g_fxActorClass = FxActor::ConstructClassDesc();
    if (!g_fxActorInstanceClass)
        g_fxActorInstanceClass = FxActorInstance::ConstructClassDesc();
    if (!g_fxPhonemeMapClass)
        g_fxPhonemeMapClass = FxPhonemeMap::ConstructClassDesc();
    FxLinkFn::Startup();
    FxArchive::Startup();
    FxActor::Startup();
}

// FUNCTION: 0x00A09F50
void FxSDKShutdown()
{
    FxActor::Shutdown();
    FxArchive::Shutdown();
    FxLinkFn::Shutdown();
    FxName::Shutdown();
    FxClass::Shutdown();
    FxClearMemoryPools();
}

// FUNCTION: 0x00A09F70
unsigned int __cdecl FxSDKGetVersion()
{
    return 1710;
}

// FUNCTION: 0x00A09F80
unsigned int __cdecl FxSDKGetLicenseeVersion()
{
    return 1000;
}

// FUNCTION: 0x00A09F90
FxString FxSDKGetLicenseeName()
{
    return FxString("Bioware Edmonton", -1);
}

// FUNCTION: 0x00A09FC0
FxString FxSDKGetLicenseeProjectName()
{
    return FxString("Bioware Edmonton Project", -1);
}

} // namespace Face
} // namespace OC3Ent
