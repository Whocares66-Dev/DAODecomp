#include <vector>
class GameModePartyPicker {
public:
    struct StageEntry {
        StageEntry();
        ~StageEntry();
        int data[13];
    };
};
// FUNCTION: 0x0076AC30 std::vector<GameModePartyPicker::StageEntry>::resize
template class std::vector<GameModePartyPicker::StageEntry>;
