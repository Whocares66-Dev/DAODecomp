#include <wchar.h>

namespace std {
class wstring {
public:
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    int unk0;
    wchar_t* chars;
    char pad8[12];
    unsigned length;
    unsigned capacity;
    ECString* Left(void* out, int count);
};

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

// FUNCTION: 0x00600270
int CCModule::RemoveNamedSlot(ECBase::ECString* volatile tag, unsigned objectId)
{
    unsigned index;
    {
        ECBase::ECString* t;
        if ((t = tag)->length <= 0x40) {
            if (t->capacity >= 8)
                index = FindTagIndex(t->chars);
            else
                index = FindTagIndex((wchar_t*)&t->chars);
        } else {
            int local[7];
            ECBase::ECString* s = ((ECBase::ECString*&)tag)->Left(local, 0x40);
            const wchar_t* name;
            if (s->capacity >= 8)
                name = s->chars;
            else
                name = (wchar_t*)&s->chars;
            index = FindTagIndex(name);
            ((std::wstring*)local)->~wstring();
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
        if (t->capacity >= 8)
            name = t->chars;
        else
            name = (wchar_t*)&t->chars;
        if (!wcsncmp(name, (wchar_t*)entry, 0x40)) {
            tagIndex.RemoveAt(index);
            return 1;
        }
    }
    return 0;
}
