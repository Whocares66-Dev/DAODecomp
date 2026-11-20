void __cdecl _invalid_parameter_noinfo();

namespace CCModule {
struct TagIndexEntry {
    int pad[34];
};
}

namespace std {
template<class T> class vector {
public:
    void erase(void* out, void* self, T* first, void* self2, T* last);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual void unk0();
    T* first;
    T* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline void CheckIter(T* p) {
        if (p > last || p < first) _invalid_parameter_noinfo();
    }
    void RemoveAt(unsigned int index);
};
}

// FUNCTION: 0x005FFEF0
void ECBase::ECDynArray<CCModule::TagIndexEntry>::RemoveAt(unsigned int index)
{
    void* loc[4];
    CCModule::TagIndexEntry* begin = first;
    if (begin != 0 && index < size()) {
        if (begin > last) _invalid_parameter_noinfo();
        loc[1] = begin;
        CCModule::TagIndexEntry* p = begin + index;
        CheckIter(p);
        loc[0] = this;
        loc[1] = p;
        CCModule::TagIndexEntry* e = p + 1;
        CheckIter(e);
        begin = first;
        if (begin > last) _invalid_parameter_noinfo();
        loc[3] = begin;
        CCModule::TagIndexEntry* r = begin + index;
        CheckIter(r);
        ((std::vector<CCModule::TagIndexEntry>*)this)->erase(&loc[2], this, r, loc[0], e);
    }
}
