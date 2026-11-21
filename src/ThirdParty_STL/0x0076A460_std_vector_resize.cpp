#include <vector>
class GameModePartyPicker {
public:
    struct StageEntry {
        int data[13];
        ~StageEntry();
    };
};
// FUNCTION: 0x0076A460 std::vector<GameModePartyPicker::StageEntry>::resize
template class std::vector<GameModePartyPicker::StageEntry>;
