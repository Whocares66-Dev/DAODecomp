// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR
#include <new>
struct FeslStorage {
    char* begin; char* end; char* cap; int unkC;
    FeslStorage* FUN_0042A250(char* first, char* last);
    __forceinline FeslStorage& operator=(const FeslStorage& src) {
        if (&src != this) FUN_0042A250(src.begin, src.end);
        return *this;
    }
};
struct FeslPair {
    FeslStorage a, b;
    FeslPair(const FeslPair& src); // 0x00438690
};
struct FeslVecAlloc {
    FeslPair* FUN_0041CE80(unsigned bytes, int flags);
    void FUN_0041CEC0(void* storage, int bytes);
};
struct FeslIter {
    FeslPair* p;
    __forceinline FeslIter() {}
    __forceinline FeslIter(FeslPair* x) : p(x) {}
    __forceinline FeslPair* base() const { return p; }
};
struct FeslFalseType { __forceinline FeslFalseType() {} };
FeslIter FUN_00438A30(FeslIter first, FeslIter last, FeslIter dest, FeslFalseType) {
    FeslIter cur = dest;
    for (; first.p != last.p; ++first.p, ++cur.p)
        ::new((void*)cur.p) FeslPair(*first.p);
    return cur;
}
static __forceinline FeslIter ucopy(FeslIter f, FeslIter l, FeslIter d) {
    return FUN_00438A30(f, l, d, FeslFalseType());
}
FeslStorage* FUN_00438B60(FeslStorage* first, FeslStorage* last, FeslStorage* dest);
struct FeslContainer {
    FeslPair* mpBegin; FeslPair* mpEnd; FeslPair* mpCapacity; FeslVecAlloc mAllocator;
    void FUN_00438ED0(FeslPair* first, FeslPair* last);
    void FUN_0043AC60(FeslIter position, const FeslPair& value);
};
// Inserts a pair at pos, shifting the suffix and growing the allocation when full.
// FUNCTION: 0x0043AC60
void FeslContainer::FUN_0043AC60(FeslIter position, const FeslPair& value) {
    if (mpEnd != mpCapacity) {
        const FeslPair* pValue = &value;
        FeslPair* pPosition = position.base();
        if (pValue >= pPosition && pValue < mpEnd) ++pValue;
        ::new((void*)mpEnd) FeslPair(*(mpEnd - 1));
        FUN_00438B60(&pPosition->a, &(mpEnd - 1)->a, &mpEnd->a);
        *pPosition = *pValue;
        ++mpEnd;
    } else {
        unsigned nPrevSize = unsigned(mpEnd - mpBegin);
        unsigned nNewSize = nPrevSize ? (2 * nPrevSize) : 1;
        FeslPair* pNewData = nNewSize ? mAllocator.FUN_0041CE80(nNewSize * sizeof(FeslPair), 0) : 0;
        FeslPair* pNewEnd = ucopy(FeslIter(mpBegin), position, FeslIter(pNewData)).base();
        ::new((void*)pNewEnd) FeslPair(value);
        pNewEnd = ucopy(position, FeslIter(mpEnd), FeslIter(++pNewEnd)).base();
        FUN_00438ED0(mpBegin, mpEnd);
        if (mpBegin) mAllocator.FUN_0041CEC0(mpBegin, (mpCapacity - mpBegin) * sizeof(FeslPair));
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}