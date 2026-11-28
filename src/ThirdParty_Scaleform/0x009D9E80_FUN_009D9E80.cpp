struct Entry
{
    unsigned int index, count;
};
struct Pair
{
    unsigned short a, b;
};
struct PageTable
{
    unsigned int size, count, capacity;
    void **pages;
    unsigned int growBy;
    void FUN_009D7930(unsigned int);
    void FUN_009F1100(unsigned int);
};
void __fastcall FUN_009D9AC0(void *);
__forceinline void appendRange(PageTable *p, const Entry &e)
{
    unsigned int page = p->size >> 6;
    if (page >= p->count)
        p->FUN_009D7930(page);

    ((Entry *)p->pages[page])[p->size & 63] = e;
    ++p->size;
}
__forceinline void appendPair(PageTable *p, Pair value)
{
    unsigned int page = p->size >> 6;
    if (page >= p->count)
        p->FUN_009F1100(page);
    ((Pair *)p->pages[page])[p->size & 63] = value;
    ++p->size;
}
// Appends a range and a pair of packed 16-bit values.
// FUNCTION: 0x009D9E80
void __fastcall FUN_009D9E80(void *self, void *, unsigned short a, unsigned short b)
{
    PageTable *ranges = (PageTable *)((char *)self + 0x34);
    if (ranges->size)
        FUN_009D9AC0(self);
    PageTable *values = (PageTable *)((char *)self + 0x20);
    Entry e = {values->size, 1};
    appendRange(ranges, e);
    Pair v = {(unsigned short)(a * 2), b};
    appendPair(values, v);
}
