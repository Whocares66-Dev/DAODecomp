#include <string.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const {
        return first == 0 ? 0 : static_cast<unsigned>(last - first);
    }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;

    __forceinline unsigned Count() const { return size(); }
    __forceinline T& Get(unsigned i) {
        if (i < Count())
            return (*this)[i];
        return s_default;
    }
};
}

class CCModule {
public:
    struct TagIndexEntry {
        wchar_t name[0x42];
        int unk84;
    };
    char pad0[0x198];
    ECBase::ECDynArray<TagIndexEntry> tagIndex;
    unsigned int FindTagIndex(const wchar_t* tag);
};

// FUNCTION: 0x005FF370
unsigned int CCModule::FindTagIndex(const wchar_t* tag)
{
    int size = tagIndex.Count();
    int lo = 0;
    int lastIndex = size - 1;
    int hi = lastIndex;
    while (lo < hi || lo == lastIndex) {
        int mid = (lo + hi) >> 1;
        if (wcscmp(tagIndex.Get(mid).name, tag) >= 0) {
            if (mid == hi) return mid;
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    return lo;
}

