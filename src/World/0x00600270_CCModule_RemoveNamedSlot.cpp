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
    unsigned FindTagIndex(const wchar_t* tag);
    int RemoveNamedSlot(ECBase::ECString* volatile tag, unsigned objectId);
};

#pragma inline_depth(0)
// FUNCTION: 0x00600270
int CCModule::RemoveNamedSlot(ECBase::ECString* volatile tag, unsigned objectId)
{
    unsigned index;
    {
        ECBase::ECString* t;
        if ((t = tag)->_Mysize <= 0x40) {
            if (t->_Myres >= 8)
                index = FindTagIndex(t->heap);
            else
                index = FindTagIndex((wchar_t*)&t->heap);
        } else {
            int local[7];
            typedef ECBase::ECString* (ECBase::ECString::*LeftInto)(void*, unsigned);
            LeftInto left = reinterpret_cast<LeftInto>(&ECBase::ECString::Left);
            ECBase::ECString* s = (((ECBase::ECString*&)tag)->*left)(local, 0x40);
            const wchar_t* name;
            if (s->_Myres >= 8)
                name = s->heap;
            else
                name = (wchar_t*)&s->heap;
            index = FindTagIndex(name);
            ((std::wstring*)local)->std::wstring::~basic_string();
        }
    }

    // Preserve the independent size and bounds reads emitted by the game.
    volatile ECBase::ECDynArray<TagIndexEntry>* arr = &tagIndex;
    for (; index < arr->size(); ++index) {
        if (arr->at(index).w[33] == (int)objectId)
            break;
    }
    if (index < arr->size()) {
        TagIndexEntry* entry = &arr->at(index);
        ECBase::ECString* t = (ECBase::ECString* volatile&)tag;
        const wchar_t* name;
        if (t->_Myres >= 8)
            name = t->heap;
        else
            name = (wchar_t*)&t->heap;
        if (!wcsncmp(name, (wchar_t*)entry, 0x40)) {
            tagIndex.RemoveAt(index);
            return 1;
        }
    }
    return 0;
}
