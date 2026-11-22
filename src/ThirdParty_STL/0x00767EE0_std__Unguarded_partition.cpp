class CCCreature;
class GameModePartyPicker {
public:
    struct StageEntry {
        unsigned int creature;
        CCCreature* clone;
        int state;
        int sortKey;
        bool isLeader;
        int addAnimation, removeAnimation, addSound, removeSound;
        int slot, stature, vfx, vfxHandle;
        ~StageEntry();
    };
};
inline bool __stdcall operator<(GameModePartyPicker::StageEntry a, GameModePartyPicker::StageEntry b) { return a.sortKey < b.sortKey; }
#include <algorithm>
#include <functional>
// FUNCTION: 0x00767EE0 std::_Unguarded_partition
template std::pair<GameModePartyPicker::StageEntry*, GameModePartyPicker::StageEntry*> std::_Unguarded_partition(GameModePartyPicker::StageEntry*, GameModePartyPicker::StageEntry*, std::less<GameModePartyPicker::StageEntry>);
