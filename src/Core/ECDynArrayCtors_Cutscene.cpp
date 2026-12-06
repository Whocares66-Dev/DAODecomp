#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "EC/Cutscene/Actor.h"
#include "EC/Cutscene/Actor/ActionFrameBufferEffect.h"

using namespace ECBase;

// the same 12-byte body, folded
template ECDynArray<EC::Cutscene::Actor::ActionFrameBufferEffect::Key>::ECDynArray(unsigned int);

// FUNCTION: 0x007D6E40 ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::ECDynArray
template ECDynArray<EC::Cutscene::Actor::ClipRecord>::ECDynArray(unsigned int);

// FUNCTION: 0x007D7940 ECBase::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::ECDynArray
template ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::ECDynArray(unsigned int);
