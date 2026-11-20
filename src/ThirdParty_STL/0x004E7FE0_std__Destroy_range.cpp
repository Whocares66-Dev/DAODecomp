#include <vector>

struct Elem14 {
    int before;
    std::vector<void*> values;
};

#pragma inline_depth(2)
namespace std {
template<class _FwdIt, class _Alloc> void __stdcall _Destroy_range(_FwdIt _First, _FwdIt _Last) {
    for (; _First != _Last; ++_First)
        _First->~Elem14();
}
}
// FUNCTION: 0x004E7FE0 std::_Destroy_range<Elem14*>
template void __stdcall std::_Destroy_range<Elem14*, std::allocator<Elem14> >(Elem14*, Elem14*);
