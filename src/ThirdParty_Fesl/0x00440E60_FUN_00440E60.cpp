// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR
#include <new>
struct FeslRecord
{
    int data[25];
    FeslRecord(const FeslRecord &);            // 0x00440910
    FeslRecord &operator=(const FeslRecord &); // 0x00440950
};
struct FeslVecAlloc
{
    FeslRecord *FUN_0041CE80(unsigned, int);
    void FUN_0041CEC0(void *, int);
};
struct FeslIter
{
    FeslRecord *p;
    __forceinline FeslIter()
    {
    }
    __forceinline FeslIter(FeslRecord *x) : p(x)
    {
    }
    __forceinline FeslRecord *base() const
    {
        return p;
    }
};
struct FeslFalseType
{
    __forceinline FeslFalseType()
    {
    }
};
FeslIter FUN_004409A0(FeslIter first, FeslIter last, FeslIter dest, FeslFalseType)
{
    FeslIter cur = dest;
    for (; first.p != last.p; ++first.p, ++cur.p)
        ::new ((void *)cur.p) FeslRecord(*first.p);
    return cur;
}
static __forceinline FeslIter ucopy(FeslIter f, FeslIter l, FeslIter d)
{
    return FUN_004409A0(f, l, d, FeslFalseType());
}
int *FUN_00440AD0(FeslRecord *, FeslRecord *, FeslRecord *);
struct FeslArray
{
    FeslRecord *mpBegin;
    FeslRecord *mpEnd;
    FeslRecord *mpCapacity;
    FeslVecAlloc mAllocator;
    void FUN_0043F250(FeslRecord *, FeslRecord *);
    void FUN_00440E60(FeslIter position, const FeslRecord &value);
};
// Inserts a record, growing the backing array when necessary.
// FUNCTION: 0x00440E60
void FeslArray::FUN_00440E60(FeslIter position, const FeslRecord &value)
{
    if (mpEnd != mpCapacity)
    {
        const FeslRecord *pValue = &value;
        FeslRecord *pPosition = position.base();
        if (pValue >= pPosition && pValue < mpEnd)
            ++pValue;
        ::new ((void *)mpEnd) FeslRecord(*(mpEnd - 1));
        FUN_00440AD0(pPosition, mpEnd - 1, mpEnd);
        *pPosition = *pValue;
        ++mpEnd;
    }
    else
    {
        unsigned nPrevSize = unsigned(mpEnd - mpBegin);
        unsigned nNewSize = nPrevSize ? (2 * nPrevSize) : 1;
        FeslRecord *pNewData = nNewSize ? mAllocator.FUN_0041CE80(nNewSize * sizeof(FeslRecord), 0) : 0;
        FeslRecord *pNewEnd = ucopy(FeslIter(mpBegin), position, FeslIter(pNewData)).base();
        ::new ((void *)pNewEnd) FeslRecord(value);
        pNewEnd = ucopy(position, FeslIter(mpEnd), FeslIter(++pNewEnd)).base();
        FUN_0043F250(mpBegin, mpEnd);
        if (mpBegin)
            mAllocator.FUN_0041CEC0(mpBegin, (mpCapacity - mpBegin) * sizeof(FeslRecord));
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}