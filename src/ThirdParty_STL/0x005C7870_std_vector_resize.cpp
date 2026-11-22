// Keep VC8's unused wide-string typedef separate from the verified declaration.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "SmartData/TokenPath.h"
struct ResizeStackBuffer {
    char data[8];
    __forceinline ~ResizeStackBuffer() {}
};
// FUNCTION: 0x005C7870 std::vector<SmartData::TokenPath>::resize
template<> __declspec(noinline) void std::vector<SmartData::TokenPath>::resize(unsigned int _Newsize, SmartData::TokenPath _Val)
{
    ResizeStackBuffer stackBuffer;
    if (size() < _Newsize)
        _Insert_n(end(), _Newsize - size(), _Val);
    else if (_Newsize < size())
        erase(begin() + _Newsize, end());
}
void (std::vector<SmartData::TokenPath>::*TokenPathResize)(unsigned int, SmartData::TokenPath) = &std::vector<SmartData::TokenPath>::resize;
