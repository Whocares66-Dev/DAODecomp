// LTCG: 0x0055DD40 is the out-of-line copy of FacialAnimation::IFaceAnimatableNode's destructor, which
// FacialAnimation/IFaceAnimatableNode.h defines inline (ObjectNode's destructor, 0x0055EF20, matches only with the
// inline body). No unit was compiled /GL: this copy is emitted by whichever file needs it out of line and comes with
// the link, so no file defines it here (dev/2026-11-24-cluster-CO.md).
// FUNCTION: 0x0055DD40
#include "../../include/FacialAnimation/IFaceAnimatableNode.h"
