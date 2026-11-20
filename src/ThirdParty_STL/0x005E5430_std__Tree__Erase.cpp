#pragma inline_depth(6)
#include <map>
// The game's std::wstring stand-in: 0x1c bytes, destructor out of line.
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
    bool operator<(const wstring& o) const;
};
struct Value { int a, b; };
// FUNCTION: 0x005E5430 std::_Tree::_Erase
template class std::map<wstring, Value>;
