#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

class Stub {
public:
    void NoOp();
};

class Core {
public:
    void VectorClear(int);
};

class MaterialPass {
public:
    virtual ~MaterialPass();
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    T* At(unsigned index) {
        if (first != 0) {
            if (index < size()) {
                return &(*this)[index];
            }
        }
        return &s_default;
    }
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
};
}

namespace std {
struct pair_tree_bool {
    int pad[3];
    pair_tree_bool();
    ~pair_tree_bool() { ((Stub*)this)->NoOp(); }
};

template<class T> struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialTechnique : public IMemoryFootprint {
public:
    MaterialTechnique();
    virtual void vf08();
    virtual void vf0C();
    virtual void GetPass();
    virtual ~MaterialTechnique();
    virtual void GetMemoryFootprint(int* a, int* b);
    std::wstring name;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    std::pair_tree_bool pr;
    std::vector<void*> vec;
};
}

// FUNCTION: 0x00507100
Graphics::MaterialTechnique::~MaterialTechnique()
{
    std::vector<void*>* v = &vec;
    ECBase::ECDynArray<MaterialPass*>* d = (ECBase::ECDynArray<MaterialPass*>*)v;
    int n = d->size();
    for (unsigned i = 0; i < (unsigned)n; ++i) {
        MaterialPass** p = d->At(i);
        delete *p;
        p = d->At(i);
        *p = 0;
    }
    ((Core*)v)->VectorClear(0);
}
