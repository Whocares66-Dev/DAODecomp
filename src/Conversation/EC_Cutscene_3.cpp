#include <xmmintrin.h>
#include "Math/VectorUA4f.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace EC { namespace Cutscene { namespace Actor {
class ActionPlayAnimation {
public:
    char pad0[0x90];
    __m128 gad;   // 0x90
    float unkA0;
    float unkA4;
    float unkA8;
    float unkAC;
    void ResetAppliedGad();
};
}}}

namespace Renderer {
class FrameBufferEffect;
}

class Core {
public:
    template <class T>
    void VectorRemoveValue(T* value);
};

extern Core g_screenFrameBufferEffects;

namespace EC {
namespace Cutscene {
namespace Actor {
class ActionFrameBufferEffect {
public:
    char pad0[0x28];
    Renderer::FrameBufferEffect* effect;
    char pad1[0x30 - 0x2C];
    unsigned char addedToScreenList;
    void Reset();
};
}
}
}

namespace EC {
namespace Cutscene {
namespace Actor {
class FollowerAniHackEntry {
public:
    FollowerAniHackEntry(const FollowerAniHackEntry& src);
    ECBase::ECString name;                             // +0x00 (0x1C)
    ECBase::ECDynArray<ECBase::ECString> list0;    // +0x1C
    ECBase::ECDynArray<ECBase::ECString> list1;    // +0x2C
};
}
}
}

using namespace EC::Cutscene::Actor;

// From src/Conversation/0x007CD360_EC_Cutscene_Actor_ActionPlayAnimation_ResetAppliedGad.cpp
// FUNCTION: 0x007CD360
void EC::Cutscene::Actor::ActionPlayAnimation::ResetAppliedGad()
{
    struct __declspec(align(16)) Quad { float x, y, z, w; };
    Quad zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    gad = *(__m128*)&zero;
    const Math::VectorUA4f* u = Math::VectorUA4f::UnitW();
    unkA0 = u->x;
    unkA4 = u->y;
    unkA8 = u->z;
    unkAC = u->w;
}

// From src/Conversation/0x007D4800_EC_Cutscene_Actor_ActionFrameBufferEffect_Reset.cpp
// FUNCTION: 0x007D4800
void EC::Cutscene::Actor::ActionFrameBufferEffect::Reset()
{
    void* e = effect;
    g_screenFrameBufferEffects.VectorRemoveValue<void*>(&e);
    addedToScreenList = 0;
}

// From src/Conversation/0x007D7640_EC_Cutscene_Actor_FollowerAniHackEntry_FollowerAniHackEntry.cpp
// FUNCTION: 0x007D7640
FollowerAniHackEntry::FollowerAniHackEntry(const FollowerAniHackEntry& src) : name(src.name), list0(src.list0), list1(src.list1) {
}
