#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxMemoryAllocationPolicy.h"
#include "OC3Ent/Face/FxObject.h"
#include "OC3Ent/Face/FxRefObject.h"
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxBone.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include "OC3Ent/Face/FxFaceGraphNodeUserProperty.h"
#include "OC3Ent/Face/FxFaceGraphNodeLink.h"
#include "OC3Ent/Face/FxCombinerNode.h"
#include "OC3Ent/Face/FxCurrentTimeNode.h"
#include "OC3Ent/Face/FxDeltaNode.h"
#include "OC3Ent/Face/FxGenericTargetNode.h"
#include "OC3Ent/Face/FxMorphTargetNode.h"
#include "OC3Ent/Face/FxEmotionsWeightNode.h"
#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxAnimCurve.h"
#include "OC3Ent/Face/FxPhonemeMap.h"

namespace OC3Ent
{
namespace Face
{

void FUN_00A08650(const FxMemoryAllocationPolicy *);
void FUN_00A0DD00();
void FUN_00A09B50();
void FUN_00A12450();
void FUN_00A0E830();
void FUN_00A0A210();
extern FxClass *g_fxObjectClass;
extern FxClass *g_fxRefObjectClass;
extern FxClass *g_fxRefStringClass;
FxClass *FUN_00A10030();
extern FxClass *g_fxNamedObjectClass;
extern FxClass *g_fxBoneClass;
extern FxClass *g_fxFaceGraphNodeClass;
extern FxClass *g_fxFaceGraphNodeUserPropertyClass;
extern FxClass *g_fxFaceGraphNodeLinkClass;
extern FxClass *g_fxBonePoseNodeClass;
FxClass *FUN_00A150F0();
extern FxClass *g_fxCombinerNodeClass;
extern FxClass *g_fxCurrentTimeNodeClass;
extern FxClass *g_fxDeltaNodeClass;
extern FxClass *g_fxGenericTargetNodeClass;
extern FxClass *g_fxMorphTargetNodeClass;
extern FxClass *g_fxEmotionsWeightNodeClass;
extern FxClass *g_fxFaceGraphClass;
extern FxClass *g_fxAnimCurveClass;
extern FxClass *g_fxAnimGroupClass;
FxClass *FUN_00A0D1A0();
extern FxClass *g_fxAnimSetClass;
FxClass *FUN_00A0B6F0();
extern FxClass *g_fxAnimClass;
FxClass *FUN_00A0D880();
extern FxClass *g_fxActorClass;
FxClass *FUN_00A0B410();
extern FxClass *g_fxActorInstanceClass;
FxClass *FUN_00A0B8A0();
extern FxClass *g_fxPhonemeMapClass;
void FUN_00A08590();
void FUN_00A09BB0();
void FUN_00A0B4D0();
void FUN_00A0DD80();
void FUN_00A0FE40();
void FUN_00A12960();

// FUNCTION: 0x00A09D70
void FxSDKStartup(const FxMemoryAllocationPolicy *p)
{
    FUN_00A08650(p);
    FUN_00A0DD00();
    FUN_00A09B50();
    if (!g_fxObjectClass)
        g_fxObjectClass = FxObject::ConstructClassDesc();
    if (!g_fxRefObjectClass)
        g_fxRefObjectClass = FxRefObject::ConstructClassDesc();
    if (!g_fxRefStringClass)
        g_fxRefStringClass = FUN_00A10030();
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
        g_fxBonePoseNodeClass = FUN_00A150F0();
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
        g_fxAnimSetClass = FUN_00A0B6F0();
    if (!g_fxAnimClass)
        g_fxAnimClass = FUN_00A0D880();
    if (!g_fxActorClass)
        g_fxActorClass = FUN_00A0B410();
    if (!g_fxActorInstanceClass)
        g_fxActorInstanceClass = FUN_00A0B8A0();
    if (!g_fxPhonemeMapClass)
        g_fxPhonemeMapClass = FxPhonemeMap::ConstructClassDesc();
    FUN_00A12450();
    FUN_00A0E830();
    FUN_00A0A210();
}

// FUNCTION: 0x00A09F50
void FxSDKShutdown()
{
    FUN_00A0B4D0();
    FUN_00A0FE40();
    FUN_00A12960();
    FUN_00A09BB0();
    FUN_00A0DD80();
    FUN_00A08590();
}

// FUNCTION: 0x00A09F70
unsigned int __cdecl FUN_00A09F70()
{
    return 1710;
}

// FUNCTION: 0x00A09F80
unsigned int __cdecl FUN_00A09F80()
{
    return 1000;
}

// FUNCTION: 0x00A09F90
FxString FUN_00A09F90()
{
    return FxString("Bioware Edmonton", -1);
}

// FUNCTION: 0x00A09FC0
FxString FUN_00A09FC0()
{
    return FxString("Bioware Edmonton Project", -1);
}

} // namespace Face
} // namespace OC3Ent
