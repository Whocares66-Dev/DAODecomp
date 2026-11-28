#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

struct Holder
{
    char pad[16];
    void *ptr;
    void Release();
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    void FUN_009A0320();
    ~GFxTextParagraphFormat() throw()
    {
        FUN_009A0320();
    }
};
class GFxTextFormat
{
  public:
    char pad[0x2c];
    GFxTextParagraphFormat paragraph;
    ~GFxTextFormat() throw();
};
struct Entry
{
    int key;
    int unk4;
    int unk8;
    int unkC;
    GFxTextFormat *value;
};
struct Table
{
    int unk0;
    unsigned mask;
    Entry entries[1];
};
void __fastcall FUN_009AA970(Table **);
struct TableOwner
{
    Table *table;
    void FUN_009ABA10();
};
struct Iterator
{
    TableOwner *owner;
    unsigned i;
    Iterator()
    {
    }
    Iterator(const Iterator &other) : owner(other.owner), i(other.i)
    {
    }
    __forceinline bool IsFinished() const
    {
        return !owner || !owner->table || i > owner->table->mask;
    }
    __forceinline GFxTextFormat *Get() const
    {
        return owner->table->entries[i].value;
    }
    __forceinline void Next()
    {
        unsigned mask = owner->table->mask;
        if (i <= mask && ++i <= mask)
        {
            do
            {
                if (owner->table->entries[i].key != -2)
                    break;
                ++i;
            } while (i <= mask);
        }
    }
};
__forceinline Iterator begin(TableOwner *p)
{
    Iterator it;
    if (!p->table)
    {
        it.owner = 0;
        it.i = 0;
    }
    else
    {
        it.i = 0;
        Table *t = p->table;
        Entry *e = t->entries;
        do
        {
            if (e->key != -2)
                break;
            ++it.i;
            ++e;
        } while (it.i <= t->mask);
        it.owner = p;
    }
    return it;
}
// Deletes the formats in the occupied table entries, then releases the table.
// FUNCTION: 0x009ABA10
void TableOwner::FUN_009ABA10()
{
    Iterator it = begin(this);
    while (!it.IsFinished())
    {
        GFxTextFormat *value = it.Get();
        if (value)
        {
            value->paragraph.GFxTextParagraphFormat::~GFxTextParagraphFormat();
            value->GFxTextFormat::~GFxTextFormat();
            GMemory::Free(value);
        }
        it.Next();
    }
    FUN_009AA970(&table);
}
