#pragma once
// The user parameter map a placed object carries (IRenderableNode::SetUserParameters 0x00541... slot 0x30
// reads it through ObjectNodeEmitter::SetUserParameters 0x005413E0): emitter name -> colour multiplier.
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"

typedef ECBase::ECHashMap<ECBase::ECString, Math::VectorUA4f> UserParamMap;
