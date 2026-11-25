#include "ECBase/ECDynArray.h"
#include <vector>
#include <string>

namespace GameModePartyPicker {
struct StageEntry {
    int d[13];
    StageEntry();
    ~StageEntry();
};
}



// FUNCTION: 0x0076B450 ECBase::ECDynArray<GameModePartyPicker::StageEntry>::Clear
template void ECBase::ECDynArray<GameModePartyPicker::StageEntry>::Clear(bool release);
