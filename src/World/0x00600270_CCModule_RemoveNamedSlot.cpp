#include <wchar.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)


namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    void RemoveAt(unsigned index);

    __forceinline unsigned size() volatile {
        T* p = first;
        return p ? (unsigned)(last - p) : 0;
    }

    __forceinline T& at(unsigned index) volatile {
        if (index < size())
            return ((ECDynArray*)this)->first[index];
        return s_default;
    }
};
}

class CCModule {
public:
    struct TagIndexEntry {
        int w[34];
    };
    char pad0[0x198];
    ECBase::ECDynArray<TagIndexEntry> tagIndex;
    unsigned FindTagIndex(const wchar_t* tag) throw();
    int RemoveNamedSlot(ECBase::ECString* tag, unsigned objectId);
};

// FUNCTION: 0x00600270
int CCModule::RemoveNamedSlot(ECBase::ECString* tag, unsigned objectId)
{
    unsigned index;
    if (tag->size() <= 0x40) {
        index = FindTagIndex(tag->c_str());
    } else {
        index = FindTagIndex(tag->Left(0x40).c_str());
    }

    // Preserve the independent size and bounds reads emitted by the game.
    volatile ECBase::ECDynArray<TagIndexEntry>* arr = &tagIndex;
    for (; index < arr->size(); ++index) {
        if (arr->at(index).w[33] == (int)objectId)
            break;
    }
    if (index < arr->size()) {
        TagIndexEntry* entry = &arr->at(index);
        if (!wcsncmp(tag->c_str(), (wchar_t*)entry, 0x40)) {
            tagIndex.RemoveAt(index);
            return 1;
        }
    }
    return 0;
}
