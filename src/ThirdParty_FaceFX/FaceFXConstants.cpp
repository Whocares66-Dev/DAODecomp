// Constants the exe keeps in .rdata and loads from memory (defined here, away from their users, so the compiler does
// not fold them).
#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include "OC3Ent/Face/FxCombinerNode.h"
#include "OC3Ent/Face/FxCurrentTimeNode.h"
#include "OC3Ent/Face/FxDeltaNode.h"
#include "OC3Ent/Face/FxGenericTargetNode.h"

namespace OC3Ent
{
namespace Face
{
FxObject *FUN_00A15080(); // FxBonePoseNode's create function
FxObject *FUN_00A17F60(); // FxMorphTargetNode's
FxObject *FUN_00A18390(); // FxEmotionsWeightNode's

extern const float DAT_00AF0D18 = 3.402823466e+38f;
extern const double DAT_00B0EC48 = 3.4028234663852886e+38;
extern const float DAT_00B35794 = 1.175494351e-38f;
extern const double DAT_00B57368 = 1.1754943508222875e-38;

// The compiled face graph's node types (FxCompiledFaceGraphNode::GetCompiledNodeType 0x00A19AC0).
extern const FxCompiledNodeType g_fxCompiledNodeTypes[9] = {
    {0, "FxCombinerNode", &FxCombinerNode::Create},
    {1, "FxDeltaNode", &FxDeltaNode::Create},
    {2, "FxCurrentTimeNode", &FxCurrentTimeNode::Create},
    {3, "FxGenericTargetNode", &FxGenericTargetNode::Create},
    {4, "FxBonePoseNode", &FUN_00A15080},
    {5, "FxMorphTargetNode", &FUN_00A17F60},
    {6, "FUnrealFaceFXMaterialParameterNode", 0},
    {7, "FUnrealFaceFXMorphNode", 0},
    {8, "FxEmotionsWeightNode", &FUN_00A18390},
};

// The compiled graph's operation identities (read by the node evaluation 0x00A19B60).
extern const float g_fxUnitRange[2] = {0.0f, 1.0f};
} // namespace Face
} // namespace OC3Ent
