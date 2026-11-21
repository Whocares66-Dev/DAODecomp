#include <intrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const { return first ? last - first : 0; }
    __forceinline T& operator[](unsigned i) {
        unsigned count = size();
        bool invalid = i >= count;
        _ReadWriteBarrier();
        if (invalid) { _invalid_parameter_noinfo(); } else { _ReadWriteBarrier(); return first[i]; }
        _ReadWriteBarrier(); return first[i];
    }
};
}

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned i) {
        if (i < this->size())
            return std::vector<T>::operator[](i);
        return s_default;
    }
};
template<class T> T ECDynArray<T>::s_default;
}

class CSAreaList {
public:
    struct Entry {
        unsigned id;
        int pad[17];
    };
    int pad0[0x2d];
    ECBase::ECDynArray<Entry> entries;
    int FindAreaIndexById(unsigned areaId);
};

// FUNCTION: 0x006FAAF0
int CSAreaList::FindAreaIndexById(unsigned areaId)
{
    for (unsigned i = 0; i < entries.size(); ++i) {
        if (entries[i].id == areaId)
            return i;
    }
    return -1;
}

