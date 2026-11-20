// Candidate for 0x0086DA10 D3DAdapterInfo::~D3DAdapterInfo.

struct D3DDISPLAYMODE { int unk[5]; };

class D3DDeviceInfo {
public:
    ~D3DDeviceInfo();
};

void __cdecl operator_delete(void* p);

namespace std {
template<class T>
class vector {
public:
    void _Tidy(bool built);
};
template<>
class vector<void*> {
public:
    void* proxy;
    void* first;
    void* last;
    void* end;
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
template<>
class vector<D3DDeviceInfo*> {
public:
    void* proxy;
    D3DDeviceInfo** first;
    D3DDeviceInfo** last;
    D3DDeviceInfo** end;
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    static D3DDeviceInfo* s_default;
    inline D3DDeviceInfo** const& begin() const { return first; }
    inline unsigned size() const { return first ? (unsigned)(last - first) : 0; }
    inline D3DDeviceInfo*& at(unsigned i) {
        D3DDeviceInfo** const& b = begin();
        D3DDeviceInfo** r;
        if (i < size())
            r = b + i;
        else
            r = &s_default;
        return *r;
    }
};
}

class CoreVectorHelper {
public:
    void VectorClear(bool b);
};

class D3DAdapterInfo {
public:
    char pad0[0x450];
    std::vector<void*> modes;               // +0x450
    std::vector<D3DDeviceInfo*> devs;       // +0x460
    ~D3DAdapterInfo();
};

// FUNCTION: 0x0086DA10
D3DAdapterInfo::~D3DAdapterInfo()
{
    ((std::vector<D3DDISPLAYMODE>*)&modes)->_Tidy(false);
    std::vector<D3DDeviceInfo*>* v = &devs;
    unsigned count;
    if (v->first == 0)
        count = 0;
    else
        count = (unsigned)(v->last - v->first);
    unsigned i = 0;
    if (count > 0) {
        do {
            D3DDeviceInfo* d = v->at(i);
            if (d != 0) {
                d->~D3DDeviceInfo();
                operator_delete(d);
            }
            ++i;
        } while (i < count);
    }
    ((CoreVectorHelper*)&devs)->VectorClear(false);
}
