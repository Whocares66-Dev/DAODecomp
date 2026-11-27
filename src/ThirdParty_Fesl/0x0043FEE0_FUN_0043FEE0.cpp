// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR
#include <new>
struct FeslVecAlloc {
    void* FUN_0041CE80(unsigned size, int unused);
    void FUN_0041CEC0(void* p, int size);
    int pad;
};
struct FeslStorage {
    char* first; char* last; char* end; int alloc;
    FeslStorage* FUN_0042A250(char* first, char* last);
};
struct FeslCopyObject {
    int data[0x78 / 4];
    FeslCopyObject& FUN_0043C430(const FeslCopyObject& rhs);
};
struct FeslRecord {
    FeslStorage storage;
    FeslCopyObject rest;
    FeslRecord(const FeslRecord& other); // 0x0043CB30
};
struct FeslIter {
    FeslRecord* p;
    __forceinline FeslIter() {}
    __forceinline FeslIter(FeslRecord* x) : p(x) {}
    __forceinline FeslRecord* base() const { return p; }
};
struct FeslFalseType { __forceinline FeslFalseType() {} };
FeslIter FUN_0043CB70(FeslIter first, FeslIter last, FeslIter dest, FeslFalseType) {
    FeslIter cur = dest;
    for (; first.p != last.p; ++first.p, ++cur.p)
        ::new((void*)cur.p) FeslRecord(*first.p);
    return cur;
}
static __forceinline FeslIter ucopy(FeslIter f, FeslIter l, FeslIter d) {
    return FUN_0043CB70(f, l, d, FeslFalseType());
}
void FUN_0043CC90(FeslRecord* first, FeslRecord* last, FeslRecord* dest);
struct FeslVector {
    FeslRecord* mpBegin; FeslRecord* mpEnd; FeslRecord* mpCapacity; FeslVecAlloc mAllocator;
    void FUN_0043B2C0(FeslRecord* first, FeslRecord* last);
    void FUN_0043FEE0(FeslIter position, const FeslRecord& value);
};
// Inserts a record at the requested position, growing the buffer when full.
// FUNCTION: 0x0043FEE0
void FeslVector::FUN_0043FEE0(FeslIter position, const FeslRecord& value) {
    if (mpEnd != mpCapacity) {
        const FeslRecord* pValue = &value;
        FeslRecord* pPosition = position.base();
        if (pValue >= pPosition && pValue < mpEnd) ++pValue;
        ::new((void*)mpEnd) FeslRecord(*(mpEnd - 1));
        FUN_0043CC90(pPosition, mpEnd - 1, mpEnd);
        if (pValue != pPosition) pPosition->storage.FUN_0042A250(pValue->storage.first, pValue->storage.last);
        pPosition->rest.FUN_0043C430(pValue->rest);
        ++mpEnd;
    } else {
        unsigned nPrevSize = unsigned(mpEnd - mpBegin);
        unsigned nNewSize = nPrevSize ? (2 * nPrevSize) : 1;
        FeslRecord* pNewData = nNewSize ? (FeslRecord*)mAllocator.FUN_0041CE80(nNewSize * sizeof(FeslRecord), 0) : 0;
        FeslRecord* pNewEnd = ucopy(FeslIter(mpBegin), position, FeslIter(pNewData)).base();
        ::new((void*)pNewEnd) FeslRecord(value);
        pNewEnd = ucopy(position, FeslIter(mpEnd), FeslIter(++pNewEnd)).base();
        FUN_0043B2C0(mpBegin, mpEnd);
        if (mpBegin) mAllocator.FUN_0041CEC0(mpBegin, (mpCapacity - mpBegin) * sizeof(FeslRecord));
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}