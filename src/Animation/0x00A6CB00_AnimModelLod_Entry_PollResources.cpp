#include "Resources.h"
#include "AnimModelLod.h"

// FUNCTION: 0x00A6CB00
bool AnimModelLod::Entry::PollResources()
{
    if (!unk50) {
        unsigned count = resources.size();
        while (unk4C < count) {
            if (resources.GetOrDefault(unk4C)->State() == 1)
                return false;
            ++unk4C;
        }
        unk50 = true;
    }
    return unk50;
}
