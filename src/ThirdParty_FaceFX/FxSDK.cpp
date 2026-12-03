#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxMemoryAllocationPolicy.h"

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
FxClass *FUN_00A12A70();
extern FxClass *g_fxRefObjectClass;
FxClass *FUN_00A17CB0();
extern FxClass *g_fxRefStringClass;
FxClass *FUN_00A10030();
extern FxClass *g_fxNamedObjectClass;
FxClass *FUN_00A12DC0();
extern FxClass *g_fxBoneClass;
FxClass *FUN_00A14A50();
extern FxClass *g_fxFaceGraphNodeClass;
FxClass *FUN_00A13DB0();
extern FxClass *g_fxFaceGraphNodeUserPropertyClass;
FxClass *FUN_00A13CE0();
extern FxClass *g_fxFaceGraphNodeLinkClass;
FxClass *FUN_00A13220();
extern FxClass *g_fxBonePoseNodeClass;
FxClass *FUN_00A150F0();
extern FxClass *g_fxCombinerNodeClass;
FxClass *FUN_00A15320();
extern FxClass *g_fxCurrentTimeNodeClass;
FxClass *FUN_00A185D0();
extern FxClass *g_fxDeltaNodeClass;
FxClass *FUN_00A17AA0();
extern FxClass *g_fxGenericTargetNodeClass;
FxClass *FUN_00A15510();
extern FxClass *g_fxMorphTargetNodeClass;
FxClass *FUN_00A17FD0();
extern FxClass *g_fxEmotionsWeightNodeClass;
FxClass *FUN_00A18400();
extern FxClass *g_fxFaceGraphClass;
FxClass *FUN_00A16310();
extern FxClass *g_fxAnimCurveClass;
FxClass *FUN_00A17230();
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
FxClass *FUN_00A178D0();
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
        g_fxObjectClass = FUN_00A12A70();
    if (!g_fxRefObjectClass)
        g_fxRefObjectClass = FUN_00A17CB0();
    if (!g_fxRefStringClass)
        g_fxRefStringClass = FUN_00A10030();
    if (!g_fxNamedObjectClass)
        g_fxNamedObjectClass = FUN_00A12DC0();
    if (!g_fxBoneClass)
        g_fxBoneClass = FUN_00A14A50();
    if (!g_fxFaceGraphNodeClass)
        g_fxFaceGraphNodeClass = FUN_00A13DB0();
    if (!g_fxFaceGraphNodeUserPropertyClass)
        g_fxFaceGraphNodeUserPropertyClass = FUN_00A13CE0();
    if (!g_fxFaceGraphNodeLinkClass)
        g_fxFaceGraphNodeLinkClass = FUN_00A13220();
    if (!g_fxBonePoseNodeClass)
        g_fxBonePoseNodeClass = FUN_00A150F0();
    if (!g_fxCombinerNodeClass)
        g_fxCombinerNodeClass = FUN_00A15320();
    if (!g_fxCurrentTimeNodeClass)
        g_fxCurrentTimeNodeClass = FUN_00A185D0();
    if (!g_fxDeltaNodeClass)
        g_fxDeltaNodeClass = FUN_00A17AA0();
    if (!g_fxGenericTargetNodeClass)
        g_fxGenericTargetNodeClass = FUN_00A15510();
    if (!g_fxMorphTargetNodeClass)
        g_fxMorphTargetNodeClass = FUN_00A17FD0();
    if (!g_fxEmotionsWeightNodeClass)
        g_fxEmotionsWeightNodeClass = FUN_00A18400();
    if (!g_fxFaceGraphClass)
        g_fxFaceGraphClass = FUN_00A16310();
    if (!g_fxAnimCurveClass)
        g_fxAnimCurveClass = FUN_00A17230();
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
        g_fxPhonemeMapClass = FUN_00A178D0();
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
