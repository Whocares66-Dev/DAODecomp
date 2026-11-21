#include <vector>
#include <string>
namespace std {
template<> vector<wstring>::~vector();
}
namespace CutscenePlayer {
struct BindRecord {
    int unk00[15];
    std::vector<std::wstring> bindings;

};
}
namespace std {
template<class Iter, class Alloc> void __stdcall _Destroy_range(Iter first, Iter last) {
    for (; first != last; ++first)
        first->CutscenePlayer::BindRecord::~BindRecord();
}
}
// FUNCTION: 0x007DD460 std::_Destroy_range<CutscenePlayer::BindRecord*>
template void __stdcall std::_Destroy_range<CutscenePlayer::BindRecord*, std::allocator<CutscenePlayer::BindRecord> >(CutscenePlayer::BindRecord*, CutscenePlayer::BindRecord*);
