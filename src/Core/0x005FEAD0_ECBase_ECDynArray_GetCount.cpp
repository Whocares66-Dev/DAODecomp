namespace CSAreaList {
struct Entry {
    int pad[18];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int GetCount();
    char pad0[0xb8];
    int unkB8;
    int unkBC;
};
}

// FUNCTION: 0x005FEAD0
unsigned int ECBase::ECDynArray<CSAreaList::Entry>::GetCount()
{
    if (unkB8 == 0) {
        return 0;
    }
    return (unkBC - unkB8) / 0x48;
}
