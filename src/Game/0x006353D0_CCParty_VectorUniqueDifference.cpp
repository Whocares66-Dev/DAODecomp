void FreeStorage(void* p);
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Core {
template<class T> class Vector {
public:
    bool VectorContains(void* p);
    int VectorIndexOf(void* p);
};
}
namespace ECBase {
template<class T> class ECDynArray : public Core::Vector<T> {
public:
    static T s_default;
    void ReserveIfAboveSize(unsigned int n);
};
}
namespace std {
template<class T> class vector : public ECBase::ECDynArray<T> {
public:
    vector(unsigned int n);
    ~vector() { if (begin) FreeStorage(begin); }
    bool empty();
    unsigned int size();
    void push_back(void* v);
    int pad;
    T* begin;
    T* end;
    T* cap;
};
}

class CCParty {
public:
    template<class T> static std::vector<T> VectorUniqueDifference(std::vector<T>* exclude, std::vector<T>* source);
};

typedef std::vector<unsigned int> UIntVec;

__forceinline unsigned SizeOf(UIntVec* a)
{
    return a->begin == 0 ? 0 : (unsigned)(((int)((char*)a->end - (char*)a->begin)) >> 2);
}

__forceinline unsigned int* ElemAt(UIntVec* a, unsigned i)
{
    if (i < SizeOf(a)) {
        if (!(i < SizeOf(a))) _invalid_parameter_noinfo();
        return &*(a->begin + i);
    }
    return &ECBase::ECDynArray<unsigned int>::s_default;
}

// FUNCTION: 0x006353D0
template<> UIntVec CCParty::VectorUniqueDifference<unsigned int>(UIntVec* exclude, UIntVec* source)
{
    UIntVec o(0);
    if (!source->empty()) {
        unsigned n = SizeOf(source);
        o.ReserveIfAboveSize(n);
        for (unsigned i = 0; i < source->size(); i++) {
            if (!exclude->VectorContains(ElemAt(source, i))) {
                unsigned int* p = ElemAt(source, i);
                if (o.VectorIndexOf(p) == -1) {
                    o.push_back(p);
                }
            }
        }
    }
    return o;
}
