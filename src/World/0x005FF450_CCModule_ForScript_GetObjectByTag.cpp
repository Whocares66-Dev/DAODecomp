#include <xstring>
// Preserve the original out-of-line standard string destruction.
#pragma push_macro("throw")
#define throw(...) ; void unusedDestructorBody() __pragma(pop_macro("throw"))
#pragma auto_inline(off)
#include "ECBase/ECString.h"
#pragma auto_inline(on)
__forceinline ECBase::ECString::~ECString() {}
#pragma strict_gs_check(on)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace ECBase {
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
    ECBase::ECString s = tag->Left(0x40);
    const wchar_t* p = s.heap;
    if (s._Myres < 8)
        p = (const wchar_t*)&s.buffer;
    unsigned idx = FindTagIndex(p);
    idx += offset;
    if (tagIndex.IsValid(idx)) {
        if (((ECBase::ECString*)&s)->operator==((const wchar_t*)&tagIndex.Get(idx))) {
            return tagIndex.At(idx)->unk84;
        }
    }
    return -1;
}
