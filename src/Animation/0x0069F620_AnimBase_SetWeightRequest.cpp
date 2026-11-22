#include "AnimWeightRequests.h"

// Layout of the request-bearing portion of an AnimBase instance.  The
// AnimBase declaration supplied by AnimWeightRequests.h only exposes calls.
class AnimBaseWeightRequestLayout {
public:
    char pad0[0x208];
    AnimWeightRequests weightRequests;
    void SetWeightRequest(int slot, int mode, float value, float blend);
};

// FUNCTION: 0x0069F620
void AnimBaseWeightRequestLayout::SetWeightRequest(int slot, int mode, float value, float blend)
{
    weightRequests.SetRequest(slot, mode, value, blend);
}
