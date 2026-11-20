#include <vector>
#include <string>
template<> std::vector<std::wstring>::~vector();
namespace CutscenePlayer { struct BindRecord { int pad[15]; std::vector<std::wstring> values; BindRecord& operator=(const BindRecord&); }; }
// FUNCTION: 0x007DE8F0 std::vector<CutscenePlayer::BindRecord>::erase
template class std::vector<CutscenePlayer::BindRecord>;
