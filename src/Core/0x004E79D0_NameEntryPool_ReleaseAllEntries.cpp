#include "ScriptVariableNames/Entry.h"  // verified class header (tools/adopt.py)

namespace std {
template <class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end_;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
};
}

class NameEntryPool {
public:
    char pad0[0x10];
    std::vector<ScriptVariableNames::Entry*> slots;
    unsigned int inUse;
    char mutex[0x20];
    void ReleaseEntry(ScriptVariableNames::Entry** p);
    void ReleaseAllEntries();
};

// FUNCTION: 0x004E79D0
void NameEntryPool::ReleaseAllEntries()
{
    unsigned int i = 0;
    if (inUse > 0) {
        do {
            ScriptVariableNames::Entry** ref;
            if (i < slots.size()) {
                ref = slots.first + i;
            } else {
                ref = &std::vector<ScriptVariableNames::Entry*>::s_default;
            }
            ReleaseEntry(ref);
            ++i;
        } while (i < inUse);
    }
    inUse = 0;
}
