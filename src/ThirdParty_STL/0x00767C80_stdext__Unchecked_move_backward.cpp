#include <vector>
#include <algorithm>
class GameModePartyPicker {
public:
    struct StageEntry {
        int unk0[13];
        StageEntry& operator=(const StageEntry&);
    };
};
// FUNCTION: 0x00767C80 stdext::_Unchecked_move_backward<GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*>
GameModePartyPicker::StageEntry* (*g_0_0)(GameModePartyPicker::StageEntry*, GameModePartyPicker::StageEntry*, GameModePartyPicker::StageEntry*) = &stdext::_Unchecked_move_backward<GameModePartyPicker::StageEntry*, GameModePartyPicker::StageEntry*>;
