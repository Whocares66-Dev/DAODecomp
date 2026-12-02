// The original translation unit of the object 0x007D98D0..0x007D9FF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ECBase/ECString.h"
#include "Gff4/StructReader.h"
#include "EC/Cutscene/Actor/ActionAnimateFace.h"
#include "FacialAnimation/FacialAnimationManager.h"

// The numeric formatting entry point constructs an ECString in the supplied
// storage.
struct FaceStringOperations
{
    ECBase::ECString &FUN_004C2840(unsigned long value, const wchar_t *format);
};

struct FaceFormattedString
{
    unsigned long storage[sizeof(ECBase::ECString) / sizeof(unsigned long)];
    FaceFormattedString(unsigned long value, ECBase::ECString *&result)
    {
        result = &((FaceStringOperations *)storage)->FUN_004C2840(value, 0);
    }
    ~FaceFormattedString()
    {
        ((ECBase::ECString *)storage)->~ECString();
    }
};

#include <stddef.h>

namespace
{
typedef EC::Cutscene::Actor::ActionAnimateFace StdLayoutClass0;

typedef char StdOffset0_wsA[offsetof(StdLayoutClass0, wsA) == 0x28 ? 1 : -1];

typedef char StdOffset0_wsB[offsetof(StdLayoutClass0, wsB) == 0x44 ? 1 : -1];

typedef char StdOffset0_field_0x60[offsetof(StdLayoutClass0, field_0x60) == 0x60 ? 1 : -1];

typedef char StdOffset0_pad_0061[offsetof(StdLayoutClass0, pad_0061) == 0x61 ? 1 : -1];

typedef char StdOffset0_field_0x64[offsetof(StdLayoutClass0, field_0x64) == 0x64 ? 1 : -1];

typedef char StdOffset0_loc68[offsetof(StdLayoutClass0, loc68) == 0x68 ? 1 : -1];

} // namespace

#include "EC/Cutscene/Actor/ActionFrameBufferEffect.h"
#include <string.h>

typedef EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue ParameterValue;

typedef std::map<ECBase::ECString, ParameterValue> ParameterMap;

template __declspec(noinline) ParameterMap::_Nodeptr ParameterMap::_Mybase::_Buynode();

template __declspec(noinline) ParameterMap::iterator ParameterMap::_Mybase::erase(iterator, iterator);

// From
// src/Conversation/0x007CE9A0_EC_Cutscene_Actor_ActionAnimateFace_Update.cpp
#define blk28 wsA
#define blk44 wsB
#define field_0x3C wsA.size()
#define field_0x58 wsB.size()
#undef blk28
#undef blk44
#undef field_0x3C
#undef field_0x58

// From
// src/Conversation/0x007D98D0_EC_Cutscene_Actor_ActionAnimateFace_ActionAnimateFace.cpp
// FUNCTION: 0x007D98D0
EC::Cutscene::Actor::ActionAnimateFace::~ActionAnimateFace()
{
    EC::Cutscene::FacialAnimationPlayer *p = actor->GetFacialAnimationPlayer();
    if (p != 0)
    {
        p->StopAnimation(0, actor->player->playedThrough == false);
        if (actor->player->skipped != false)
        {
            p->CancelFadeOut();
        }
    }
    FacialAnimation::FacialAnimationManager *m = FacialAnimation::FacialAnimationManager::Get();
    m->UnloadAnimSet(&wsA);
    field_0x60 = 0;
}

// FUNCTION: 0x007D99B0
EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterSet::ParameterSet(ParameterValue parameter)
{
    char buffer[sizeof(parameter)];
    memcpy(buffer, &parameter, sizeof(parameter));
    memcpy(&value, buffer, sizeof(value));
}

// FUNCTION: 0x007D9A80
EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterSet::~ParameterSet()
{
}
