#include <windows.h>
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

struct Holder
{
    void Release() throw();
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    __forceinline ~GFxTextParagraphFormat() throw()
    {
        ((Holder *)this)->Release();
    }
};
class GFxTextFormat
{
  public:
    char pad[0x2c];
    GFxTextParagraphFormat paragraph;
    ~GFxTextFormat() throw();
};
struct RefData
{
    int a, b;
    volatile LONG refs;
};
struct RefPtr
{
    RefData *p;
    RefPtr(const RefPtr &x) throw() : p(x.p)
    {
        InterlockedExchangeAdd(&p->refs, 1);
    }
};
struct Handle
{
    int a;
    RefData *volatile p;
    unsigned hash;
};
void __fastcall FUN_009A90C0(Handle *, void *, int, RefPtr);
struct Entry
{
    int a, b, c;
    GFxTextFormat *value;
    int d;
};
struct Data
{
    int count;
    volatile unsigned mask;
    int pad;
    Entry entries[1];
};
static struct
{
    Data *data;
    int FUN_009AA900(const Handle &, unsigned);
    void FUN_009AAE40(const Handle *);
    // Finds and frees a format associated with the given key.
    // FUNCTION: 0x009ABDD0
    void FUN_009ABDD0(int n, const RefPtr &p)
    {
        Handle key;
        ((void(__thiscall *)(Handle *, int, RefPtr))FUN_009A90C0)(&key, n, p);
        if (data)
        {
            unsigned index = data->mask & key.hash;
            int i = FUN_009AA900(key, index);
            if (i >= 0)
            {
                Entry *e = &data->entries[i];
                if (e && &e->value)
                {
                    GFxTextFormat *v = e->value;
                    if (v)
                    {
                        v->paragraph.GFxTextParagraphFormat::~GFxTextParagraphFormat();
                        v->~GFxTextFormat();
                        GMemory::Free(v);
                    }
                    FUN_009AAE40(&key);
                }
            }
        }
        RefData *q = key.p;
        if (InterlockedExchangeAdd(&q->refs, -1) - 1 == 0)
            GMemory::Free(q);
    }
} table;

void invoke(int n, const RefPtr &p)
{
    table.FUN_009ABDD0(n, p);
}
