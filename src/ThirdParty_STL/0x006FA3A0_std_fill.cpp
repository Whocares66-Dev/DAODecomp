#include <algorithm>

#pragma pack(push, 1)
class CResRef {
public:
    int pad0[8];
    char unk20;
    char unk21[0x20];
    void* CopyLowered(void* out, void* src);
};
#pragma pack(pop)

#pragma pack(push, 1)
struct Out65 {
    unsigned short s;
    unsigned char c;
    int w[15];
    unsigned short t;
};
#pragma pack(pop)

namespace CSAreaList {
struct Entry {
    int key;        // +0
    CResRef ref;    // +4, 0x41 bytes
    Entry& operator=(const Entry& o) {
        key = o.key;
        Out65 tmp;
        ref.CopyLowered(tmp.w, (void*)&o.ref);
        return *this;
    }
};
}

// FUNCTION: 0x006FA3A0 std::_Fill<CSAreaList::Entry*,CSAreaList::Entry>
template void std::_Fill<CSAreaList::Entry*,CSAreaList::Entry>(CSAreaList::Entry*, CSAreaList::Entry*, const CSAreaList::Entry&);
