namespace std {
template<class A, class B> struct pair {
    A first;
    B second;
};
template<class T> class vector {
public:
    void push_back(void* v);
    int pad[4];
};
}

typedef std::pair<unsigned int, unsigned int> Entry;

class Stub {
public:
    unsigned VectorSize_Shift3();
};

void FreeStorage(void* p);
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned count);
    ~ECDynArray() { if (begin) FreeStorage(begin); }
    bool IsEmpty();
    bool Contains(void* p);
    int IndexOf(void* p);
    void Reserve(unsigned n);
    int unk0;
    T* begin;
    T* end;
    T* cap;
};
}

typedef ECBase::ECDynArray<Entry> PairArray;

class AbilityChains {
public:
    static Entry s_outOfRangeEntry;
    static PairArray CollectEntriesNotIn(PairArray* list, PairArray* other);
};

__forceinline unsigned SizeOf(PairArray* a)
{
    return a->begin == 0 ? 0 : (unsigned)(((int)((char*)a->end - (char*)a->begin)) >> 3);
}

__forceinline Entry* Data(PairArray* a)
{
    return a->begin == 0 ? 0 : a->begin;
}

__forceinline Entry& RefAt(PairArray* a, unsigned i)
{
    if (i < SizeOf(a)) {
        if (!(i < SizeOf(a))) _invalid_parameter_noinfo();
        return *(a->begin + i);
    }
    return AbilityChains::s_outOfRangeEntry;
}

__forceinline Entry* ElemAt(PairArray* a, unsigned i)
{
    return &RefAt(a, i);
}

// FUNCTION: 0x0062E2C0
PairArray AbilityChains::CollectEntriesNotIn(PairArray* l, PairArray* oth)
{
    PairArray o(0);
    if (!oth->IsEmpty()) {
        unsigned n = SizeOf(oth);
        o.Reserve(n);
        for (unsigned i = 0; i < ((Stub*)oth)->VectorSize_Shift3(); i++) {
            if (!l->Contains(ElemAt(oth, i))) {
                Entry* p = ElemAt(oth, i);
                if (o.IndexOf(p) == -1) {
                    ((std::vector<Entry>*)&o)->push_back(p);
                }
            }
        }
    }
    return o;
}
