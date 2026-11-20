extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } storage;
    unsigned size;
    unsigned capacity;
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    std::wstring Left(int n);
    bool operator==(unsigned short* text);
};

template<class T> class ECDynArray {
public:
    static ECDynArray s_default;
    int unk0;
    T* first;
    T* last;
    T* At(unsigned int index);
    __forceinline unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline bool IsValid(unsigned int i) const { return first != 0 && i < Count(); }
    __forceinline T& Get(unsigned int i) { if (i < Count()) { _ReadWriteBarrier(); return *(T*)(i * 0x88 + (char*)first); } return *(T*)&s_default; }
};
}

class CCModule {
public:
    struct TagIndexEntry {
        char pad0[0x84];
        int unk84;
    };
    char pad0[0x198];
    ECBase::ECDynArray<TagIndexEntry> tagIndex;
    unsigned int FindTagIndex(const wchar_t* tag);
    int ForScript_GetObjectByTag(ECBase::ECString* tag, int offset);
};

// FUNCTION: 0x005FF450
int CCModule::ForScript_GetObjectByTag(ECBase::ECString* tag, int offset)
{
    std::wstring s = tag->Left(0x40);
    const wchar_t* p = s.storage.ptr;
    if (s.capacity < 8)
        p = (const wchar_t*)&s.storage;
    unsigned idx = FindTagIndex(p);
    idx += offset;
    if (tagIndex.IsValid(idx)) {
        if (((ECBase::ECString*)&s)->operator==((unsigned short*)&tagIndex.Get(idx))) {
            return tagIndex.At(idx)->unk84;
        }
    }
    return -1;
}
