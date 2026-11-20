class CCCreature;
class GameModePartyPicker {
public:
    struct StageEntry {
        unsigned int creature;
        CCCreature* clone;
        int state;
        int sortKey;
        bool isLeader;
        int addAnimation;
        int removeAnimation;
        int addSound;
        int removeSound;
        int slot;
        int stature;
        int vfx;
        int vfxHandle;
        ~StageEntry();
    };
};
bool __stdcall operator<(GameModePartyPicker::StageEntry, GameModePartyPicker::StageEntry);
#include <algorithm>
#include <functional>

// The caller uses std::less<StageEntry>; the packet's function-pointer predicate label is incorrect.
// FUNCTION: 0x007667D0 std::_Median
template void std::_Median(GameModePartyPicker::StageEntry*, GameModePartyPicker::StageEntry*, GameModePartyPicker::StageEntry*, std::less<GameModePartyPicker::StageEntry>);
