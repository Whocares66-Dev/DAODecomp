#include <algorithm>
struct AbilityHeader {
    int pad0[2];
    int unk8;
    unsigned short unkc;
    unsigned short pad0e;
    AbilityHeader& operator=(const AbilityHeader& other) {
        const unsigned short* p = &other ? &other.unkc : 0;
        unkc = *p;
        const int* q = &other ? &other.pad0[1] : 0;
        unk8 = q[1];
        return *this;
    }
};
// FUNCTION: 0x006AE510 std::_Fill<AbilityHeader>
template void std::_Fill(AbilityHeader*, AbilityHeader*, const AbilityHeader&);


