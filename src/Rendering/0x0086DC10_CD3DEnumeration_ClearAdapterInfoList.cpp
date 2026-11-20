namespace std {
template<class T> class vector {
public:
    void* proxy;
    T* first; T* last; T* end;
    static T s_default;
    inline T* const& begin() const { return first; }
    inline unsigned size() const { return first ? (unsigned)(last - first) : 0; }
    inline T& at(unsigned i) {
        T* const& b = begin();
        T* r;
        if (i < size()) r = b + i;
        else r = &s_default;
        return *r;
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeMemory);
};
}
class D3DAdapterInfo {
public:
    ~D3DAdapterInfo();
};
namespace ECMemory { void __cdecl operator_delete(void* p); }
class CD3DEnumeration {
public:
    int pad0[0x5c / 4];
    ECBase::ECDynArray<D3DAdapterInfo*> list5c;
    void ClearAdapterInfoList();
};
// FUNCTION: 0x0086DC10
void CD3DEnumeration::ClearAdapterInfoList()
{
    D3DAdapterInfo** first = list5c.first;
    ECBase::ECDynArray<D3DAdapterInfo*>* v = &list5c;
    unsigned count;
    if (first == 0) count = 0;
    else count = (unsigned)(v->last - first);
    unsigned i = 0;
    if (count > 0) {
        do {
            D3DAdapterInfo* d = v->at(i);
            if (d != 0) {
                d->~D3DAdapterInfo();
                ECMemory::operator_delete(d);
            }
            ++i;
        } while (i < count);
    }
    v->Clear(false);
}
