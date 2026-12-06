#include "PCH/AnimationPCH.h"
#include "AnimWeightRequests.h"
#include "AnimBase.h"
#include <stddef.h>

// the exe calls resize(n) out of line (0x007F4CC0)
template __declspec(noinline) void std::vector<AnimWeightRequests::Request>::resize(size_type);

__forceinline double MaxWeight(double a, double b)
{
    return a < b ? b : a;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace
{
typedef AnimWeightRequests StdLayoutClass0;
typedef char StdOffset0_owner[offsetof(StdLayoutClass0, owner) == 0x0 ? 1 : -1];
typedef char StdOffset0_animId[offsetof(StdLayoutClass0, animId) == 0x4 ? 1 : -1];
typedef char StdOffset0_requests[offsetof(StdLayoutClass0, requests) == 0x8 ? 1 : -1];
typedef char StdOffset0_started[offsetof(StdLayoutClass0, started) == 0x18 ? 1 : -1];
typedef char StdOffset0_pad_0019[offsetof(StdLayoutClass0, pad_0019) == 0x19 ? 1 : -1];
} // namespace

// From src/Animation/0x007F4A50_AnimWeightRequests_Apply.cpp
// FUNCTION: 0x007F4A50
void AnimWeightRequests::Apply(float blendTime)
{
    if (owner == 0)
    {
        return;
    }
    float prod = 0.0f;
    float scale = 1.0f;
    for (unsigned i = 0; i < requests.size(); ++i)
    {
        if (Get(&requests, i).kind == 1)
        {
            if (Get(&requests, i).weight > prod)
                prod = Get(&requests, i).weight;
        }
        else if (Get(&requests, i).kind == 2)
        {
            float f = Get(&requests, i).weight > 0.0f ? Get(&requests, i).weight : 0.0f;
            scale *= f;
        }
    }
    double positive = 0.0;
    if (0.0 < scale * prod)
        positive = scale * prod;
    prod = (float)(positive < 1.0 ? (0.0 < scale * prod ? scale * prod : 0.0) : 1.0);
    if (started)
        owner->SetWeightById(animId, prod, blendTime, 0);
    else
        started = owner->PlayAnimationById(animId, 1.0f, 0.0f, prod, blendTime, 0, false);
}

// From src/Animation/0x007F4C40_AnimWeightRequests_AnimWeightRequests.cpp
// FUNCTION: 0x007F4C40
AnimWeightRequests::~AnimWeightRequests()
{
}

// From src/Animation/0x007F4CE0_AnimWeightRequests_AnimWeightRequests.cpp
// FUNCTION: 0x007F4CE0
AnimWeightRequests::AnimWeightRequests(AnimBase *owner, unsigned int animId)
    : owner(owner), animId(animId), requests(0), started(false)
{
}

// From src/Animation/0x007F4D10_AnimWeightRequests_SetRequest.cpp
// FUNCTION: 0x007F4D10
void AnimWeightRequests::SetRequest(unsigned int slot, int mode, float weight, float blendTime)
{
    ECBase::ECDynArray<Request> *v = &requests;
    if (!(slot < v->size()))
        v->resize(slot + 1);
    Get(v, slot).weight = weight;
    Get(v, slot).kind = mode;
    Apply(blendTime);
}

__declspec(selectany) AnimWeightRequests::Request AnimWeightRequests::s_defaultRequest;
