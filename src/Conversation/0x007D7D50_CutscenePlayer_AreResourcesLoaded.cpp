#include "CutscenePlayer.h"
#include "Resources.h"
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x007D7D50
char CutscenePlayer::AreResourcesLoaded()
{
    unsigned int index = 0;
    while (index < reinterpret_cast<ECBase::ECDynArray<Resources>*>(preloads)->size()) {
        if (reinterpret_cast<ECBase::ECDynArray<Resources>*>(preloads)->GetOrDefault(index)->State() != 2) {
            if ((flags & 1) == 0) {
                return 0;
            }
            if (!Resources::WaitLoaded(reinterpret_cast<ECBase::ECDynArray<Resources>*>(preloads)->GetOrDefault(index))) {
                reinterpret_cast<ECBase::ECDynArray<Resources>*>(preloads)->SwapRemoveAt(index);
                state = 6;
                return 0;
            }
        }
        index = index + 1;
    }
    return 1;
}
