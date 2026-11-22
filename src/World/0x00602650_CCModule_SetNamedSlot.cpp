#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void InsertVectorElementAt(const T& val, unsigned int index);
};
}

struct TagIndexEntry {
    wchar_t name[66];
    int value;
};

class CCModule {
public:
    char pad0[0x198];
    ECBase::ECDynArray<TagIndexEntry> tagIndex;
    unsigned int FindTagIndex(const wchar_t* tag);
    int SetNamedSlot(ECBase::ECString* a, int b);
};

// FUNCTION: 0x00602650
int CCModule::SetNamedSlot(ECBase::ECString* a, int b)
{
    ECBase::ECString s = a->Left(0x40);
    const wchar_t* tag = s.heap;
    if (s._Myres < 8) {
        tag = (const wchar_t*)&s.heap;
    }
    unsigned int index = FindTagIndex(tag);
    TagIndexEntry e;
    e.value = b;
    const wchar_t* p = s.heap;
    if (s._Myres < 8) {
        p = (const wchar_t*)&s.heap;
    }
    wchar_t* d = e.name;
    wchar_t c;
    do {
        c = *p;
        *d = c;
        ++p;
        ++d;
    } while (c != 0);
    if ((int)index < (int)tagIndex.size()) {
        tagIndex.InsertVectorElementAt(e, index);
    } else {
        tagIndex.push_back(e);
    }
    return 1;
}
