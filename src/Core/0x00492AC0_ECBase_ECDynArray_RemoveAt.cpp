void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
struct OnlineRec68 {
    int pad[26];
};
template<class T> class ECDynArray;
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
    void RemoveAt(unsigned int index);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline void CheckIter(T* p) {
        if (p > last || p < first) _invalid_parameter_noinfo();
    }
    int pad0;
    T* first;
    T* last;
};
}

// FUNCTION: 0x00492AC0
void ECBase::ECDynArray<ECBase::OnlineRec68>::RemoveAt(unsigned int index)
{
    void* loc[4];
    OnlineRec68* begin = first;
    if (begin != 0 && index < size()) {
        if (begin > last) _invalid_parameter_noinfo();
        loc[1] = begin;
        OnlineRec68* p = begin + index;
        CheckIter(p);
        loc[0] = this;
        loc[1] = p;
        OnlineRec68* e = p + 1;
        CheckIter(e);
        begin = first;
        if (begin > last) _invalid_parameter_noinfo();
        loc[3] = begin;
        OnlineRec68* r = begin + index;
        CheckIter(r);
        ((std::vector<OnlineRec68>*)this)->erase(&loc[2], this, r, loc[0], e);
    }
}
