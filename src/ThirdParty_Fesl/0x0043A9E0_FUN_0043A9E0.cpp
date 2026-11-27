// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR
#include <new>
struct FeslAllocTag {
    int unk;
    void FUN_0041CE70(const FeslAllocTag*);
};
struct FeslStorage {
    char* begin; char* current;
    FeslStorage* FUN_0042A250(char*, char*);
};
struct FeslBuffer : FeslStorage {
    char* end;
    FeslAllocTag allocTag;
    void FUN_00433270(const char*, const char*);
    __forceinline FeslBuffer(const FeslBuffer& o) {
        begin = 0; current = 0; end = 0;
        allocTag.FUN_0041CE70(&o.allocTag);
        FUN_00433270(o.begin, o.current);
    }
};
struct FeslVecAlloc {
    void* FUN_0041CE80(unsigned bytes, int flags);
    void FUN_0041CEC0(void* data, int bytes);
};
struct FeslIter {
    FeslBuffer* p;
    __forceinline FeslIter() {}
    __forceinline FeslIter(FeslBuffer* x) : p(x) {}
    __forceinline FeslBuffer* base() const { return p; }
};
struct FeslFalseType { __forceinline FeslFalseType() {} };
FeslIter FUN_00438AC0(FeslIter first, FeslIter last, FeslIter dest, FeslFalseType) {
    FeslIter cur = dest;
    for (; first.p != last.p; ++first.p, ++cur.p)
        ::new((void*)cur.p) FeslBuffer(*first.p);
    return cur;
}
static __forceinline FeslIter ucopy(FeslIter f, FeslIter l, FeslIter d) {
    return FUN_00438AC0(f, l, d, FeslFalseType());
}
FeslBuffer* __cdecl FUN_00438B20(FeslBuffer* first, FeslBuffer* last, FeslBuffer* dest);
namespace eastl {
template<class T> struct vector {
    T* mpBegin; T* mpEnd; T* mpCapacity; FeslVecAlloc mAllocator;
    void FUN_00438650(T*, T*);
    void FUN_0043A9E0(FeslIter position, const T& value);
};
}
// Inserts a copy of a buffer at pos, growing the vector if its storage is full.
// FUNCTION: 0x0043A9E0
void eastl::vector<FeslBuffer>::FUN_0043A9E0(FeslIter position, const FeslBuffer& value) {
    if (mpEnd != mpCapacity) {
        const FeslBuffer* pValue = &value;
        FeslBuffer* pPosition = position.base();
        if (pValue >= pPosition && pValue < mpEnd) ++pValue;
        ::new((void*)mpEnd) FeslBuffer(*(mpEnd - 1));
        FUN_00438B20(pPosition, mpEnd - 1, mpEnd);
        if (pValue != pPosition) pPosition->FUN_0042A250(pValue->begin, pValue->current);
        ++mpEnd;
    } else {
        unsigned nPrevSize = unsigned(mpEnd - mpBegin);
        unsigned nNewSize = nPrevSize ? (2 * nPrevSize) : 1;
        FeslBuffer* pNewData = nNewSize ? static_cast<FeslBuffer*>(mAllocator.FUN_0041CE80(nNewSize * sizeof(FeslBuffer), 0)) : 0;
        FeslBuffer* pNewEnd = ucopy(FeslIter(mpBegin), position, FeslIter(pNewData)).base();
        ::new((void*)pNewEnd) FeslBuffer(value);
        pNewEnd = ucopy(position, FeslIter(mpEnd), FeslIter(++pNewEnd)).base();
        FUN_00438650(mpBegin, mpEnd);
        if (mpBegin) mAllocator.FUN_0041CEC0(mpBegin, (mpCapacity - mpBegin) * sizeof(FeslBuffer));
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}