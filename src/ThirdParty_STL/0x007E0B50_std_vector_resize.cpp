#include <vector>
#include <string>
template<> std::vector<std::wstring>::~vector();
class CutscenePlayer {
public:
    struct BindRecord {
        int unk0[15];
        std::vector<std::wstring> unk3C;
    };
};
// FUNCTION: 0x007E0B50 std::vector<CutscenePlayer::BindRecord>::resize
template class std::vector<CutscenePlayer::BindRecord>;

