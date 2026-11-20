#include <string>

struct AddInRecord {
    std::wstring name;
    int unk1C[78];
    int sortKey;
    int unk158[83];
    ~AddInRecord();
};

namespace std {
template<class T> void __stdcall _Destroy_range(T first, T last) {
    for (; first != last; first = (T)((char*)first + 0x2a4))
        first->~AddInRecord();
}
}
// FUNCTION: 0x005DC3C0 std::_Destroy_range<AddInRecord*>
template void std::_Destroy_range<AddInRecord*>(AddInRecord*, AddInRecord*);
