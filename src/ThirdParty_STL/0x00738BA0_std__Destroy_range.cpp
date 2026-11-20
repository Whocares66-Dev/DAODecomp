namespace std {
class wstring {
public:
    int pad[7];          // 0x1c bytes, as the library's wstring
    ~wstring();          // out of line at 0x004C0DB0
};

template<class _Ty> class allocator {
};
}

namespace GUICharGen {
struct SliderEntry {
    int unk0;
    int unk4;
    int unk8;
    std::wstring name;     // +0x0C, destroyed by the implicit destructor
    int unk28[10];         // pad to 0x50
};
}

namespace std {
template<class _FwdIt, class _Alloc> void __stdcall _Destroy_range(_FwdIt _First, _FwdIt _Last) {
    for (; _First != _Last; ++_First)
        _First->GUICharGen::SliderEntry::~SliderEntry();
}
}
// FUNCTION: 0x00738BA0 std::_Destroy_range<GUICharGen::SliderEntry *,std::allocator<GUICharGen::SliderEntry> >
template void __stdcall std::_Destroy_range<GUICharGen::SliderEntry *, std::allocator<GUICharGen::SliderEntry> >(GUICharGen::SliderEntry *, GUICharGen::SliderEntry *);
