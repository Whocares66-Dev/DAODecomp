#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "AnimationEvent.h"

using ECBase::ECDynArray;

// FUNCTION: 0x00699560
template <> inline __declspec(noinline) void ECDynArray<AnimationEvent *>::DeleteAll(bool release)
{
    const size_t count = size();
    for (size_t i = 0; i < count; ++i)
    {
        AnimationEvent *event = ElementAt(i);
        if (event != 0)
        {
            delete event;
        }
    }
    if (release)
    {
        clear();
        std::vector<AnimationEvent *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}
extern __declspec(selectany) void (ECDynArray<AnimationEvent *>::*const g_emit_AnimationEventPtr_DeleteAll)(bool) =
    &ECDynArray<AnimationEvent *>::DeleteAll;
