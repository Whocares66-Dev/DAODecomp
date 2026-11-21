#include <vector>
class CCArea {
public:
    struct StageEntry {
        int unk0[20];
        StageEntry& operator=(const StageEntry&);
    };
};
// FUNCTION: 0x0067E570 stdext::_Unchecked_move_backward<CCArea::StageEntry*,CCArea::StageEntry*>
CCArea::StageEntry* (*g_0_0)(CCArea::StageEntry*, CCArea::StageEntry*, CCArea::StageEntry*) =
    &stdext::_Unchecked_move_backward<CCArea::StageEntry*, CCArea::StageEntry*>;
