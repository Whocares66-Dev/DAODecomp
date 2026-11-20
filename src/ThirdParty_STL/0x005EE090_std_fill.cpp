#include <algorithm>
namespace std {
class wstring {
public:
    int storage[7];
    wstring& operator=(const wstring&);
};
}
struct FillElem { std::wstring text; int a; void* ptr; int b; unsigned char c[4]; };
// FUNCTION: 0x005EE090 std::_Fill<FillElem*,FillElem>
template void std::_Fill<FillElem*, FillElem>(FillElem*, FillElem*, const FillElem&);
