#include "OC3Ent/Face/FxCombinerNode.h"
#include "OC3Ent/Face/FxMorphTargetNode.h"

// Shared slot-5 override (FxMorphTargetNode / FxEmotionsWeightNode) forwarding to base CopyData (ICF-folded with FxCombinerNode::vfunction6).
// FUNCTION: 0x00A180A0
void OC3Ent::Face::FxMorphTargetNode::vfunction6(OC3Ent::Face::FxFaceGraphNode* dst)
{
    reinterpret_cast<OC3Ent::Face::FxCombinerNode*>(this)->FxCombinerNode::vfunction6(dst);
}
