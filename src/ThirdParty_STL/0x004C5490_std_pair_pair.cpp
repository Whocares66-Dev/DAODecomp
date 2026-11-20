#include <memory>
#include <utility>
namespace std {
struct wstring {
    wstring(const wstring& other);
    ~wstring();
    int pad0[7];
};
}
struct Value { int unk0, unk4, unk8, unkC, unk10; };
typedef std::pair<const std::wstring, Value> Pair;
// FUNCTION: 0x004C5490 std::_Construct
template void std::_Construct<Pair, Pair>(Pair*, const Pair&);
