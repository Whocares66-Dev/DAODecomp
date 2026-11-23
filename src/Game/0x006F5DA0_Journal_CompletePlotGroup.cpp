#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace std {
template<> struct vector<void*, allocator<void*> > {
    int unk00;
    void** first;
    void** last;
    void** end;
    vector(void* other);
    int size() const { return first == 0 ? 0 : ((int)last - (int)first) >> 2; }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class JournalEntry {
public:
    char pad0[0x58];
};

class Journal {
public:
    char pad0[0x58];
    Stub plotList;
    void CompletePlot(void* resref, bool fireEvent);
    void CompletePlotGroup(void* groupName, bool postEvent);
};

// FUNCTION: 0x006F5DA0
void Journal::CompletePlotGroup(void* groupName, bool postEvent)
{
    std::vector<void*> ids(plotList.GetAddress_0xC());
    unsigned int count = ids.size();
    for (unsigned int i = 0; i < count; ++i) {
        JournalEntry** p;
        if (ids.first != 0 && i < (unsigned int)(((int)ids.last - (int)ids.first) >> 2)) {
            p = (JournalEntry**)(ids.first + i);
        } else {
            p = &ECBase::ECDynArray<JournalEntry*>::s_default;
        }
        if (((ECBase::ECString*)((Stub*)((char*)*p + 0x148))->GetAddress_0xC())->operator==(*(const ECBase::ECString*)groupName)) {
            if (i < (unsigned int)ids.size()) {
                p = (JournalEntry**)(ids.first + i);
            } else {
                p = &ECBase::ECDynArray<JournalEntry*>::s_default;
            }
            CompletePlot(((Stub*)((char*)*p + 0x58))->GetAddress_0xC(), postEvent);
        }
    }
}
