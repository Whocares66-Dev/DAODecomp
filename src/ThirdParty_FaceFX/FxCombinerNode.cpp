#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxCombinerNode.h"

namespace OC3Ent {
namespace Face {

extern FxClass *DAT_00C4BDB0;
FxClass *CreateFxFaceGraphNodeClass();

extern FxClass *DAT_00C4BDBC;
FxClass *CreateFxCombinerNodeClass();

// FUNCTION: 0x00A15220
FxFaceGraphNode *FxCombinerNode::Clone() {
  FxFaceGraphNode *node = new FxCombinerNode;
  vfunction6(node);
  return node;
}

// FUNCTION: 0x00A152A0
void FxCombinerNode::Serialize(FxArchive &arc) {
  FxFaceGraphNode::Serialize(arc);
  arc.FUN_00A0F520("FxCombinerNode", 0, 0);
}

// FUNCTION: 0x00A152C0
FxObject *FxCombinerNode::Create() { return new FxCombinerNode; }

// FUNCTION: 0x00A15320
FxClass *CreateFxCombinerNodeClass() {
  return new FxClass("FxCombinerNode", 0,
                     DAT_00C4BDB0
                         ? DAT_00C4BDB0
                         : (DAT_00C4BDB0 = CreateFxFaceGraphNodeClass()),
                     sizeof(FxCombinerNode), FxCombinerNode::Create);
}

// FUNCTION: 0x00A153E0
FxClass *FxCombinerNode::vf00() {
  FxClass *type = DAT_00C4BDBC;
  if (!type)
    DAT_00C4BDBC = type = CreateFxCombinerNodeClass();
  return type;
}

// FUNCTION: 0x00A15400
void FxCombinerNode::vf04() {
  FxClass *type = DAT_00C4BDBC;
  if (!type)
    DAT_00C4BDBC = type = CreateFxCombinerNodeClass();
  type->GetCurrentVersion();
}

// FUNCTION: 0x00A15420
void FxCombinerNode::vfunction6(FxFaceGraphNode *dst) {
  if (dst)
    FxFaceGraphNode::vfunction6(dst);
}

} // namespace Face
} // namespace OC3Ent
