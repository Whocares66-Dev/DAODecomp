#include <vector>
#include <string>
namespace std {
template<> basic_string<wchar_t>::~basic_string();
}
struct OnlineRec24 {
    int unk0, unk4;
    std::wstring name;
    bool operator==(const OnlineRec24& o) const { return unk0 == o.unk0; }
    bool operator<(const OnlineRec24& o) const { return unk0 < o.unk0; }
};
// FUNCTION: 0x00480C60 std::vector<OnlineRec24>::_Destroy
template class std::vector<OnlineRec24>;
