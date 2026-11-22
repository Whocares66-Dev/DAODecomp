#include "ECBase/ECString.h"
#include <algorithm>
inline int std::wstring::compare(unsigned _Off, unsigned _N0, const wchar_t *_Ptr, unsigned _Count) const {
    if (_Mysize < _Off) std::_String_base::_Xran();
    if (_Mysize - _Off < _N0) _N0 = _Mysize - _Off;
    unsigned _Ans = std::char_traits<wchar_t>::compare(_Myptr() + _Off, _Ptr, _N0 < _Count ? _N0 : _Count);
    return (_Ans != 0 ? (int)_Ans : _N0 < _Count ? -1 : _N0 == _Count ? 0 : +1);
}
namespace SmartData { template<class T> class Attribute { public: int pad[3]; T value; __declspec(noinline) T& Get() { return value; } }; }
class CodexEntry { public: char pad[0x58]; SmartData::Attribute<ECBase::ECString> resRef; };
struct CodexEntryNameLess { bool operator()(CodexEntry* a, CodexEntry* b) const { const std::wstring& right = b->resRef.Get(); const std::wstring& left = a->resRef.Get(); return left.compare(0, left._Mysize, right._Myptr(), right.size()) < 0; } };
// FUNCTION: 0x006EE640 std::_Insertion_sort<CodexEntry**,CodexEntryNameLess>
template void std::_Insertion_sort(CodexEntry**, CodexEntry**, CodexEntryNameLess);
