#include <math.h>

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* ptr);
};

class GRefCountBaseImpl;
struct RefOps {
    void (__thiscall *addRef)(GRefCountBaseImpl*);
    void (__fastcall *release)(GRefCountBaseImpl*, int);
};

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    unsigned unk4;
    RefOps* unk8;
    int unkC;
};

class GFxTextParagraphFormat : public GRefCountBaseImpl {};

struct Entry {
    int next;
    unsigned bucket;
    GFxTextParagraphFormat* format;
};

struct Table {
    unsigned count, mask;
    Entry entries[1];
};

void __fastcall FUN_009151B0(Table**);

// The hash call takes a stack functor in ECX.
struct FormatHash {
    unsigned FUN_009A0770(const GFxTextParagraphFormat*) const;
};

struct TableRef {
    Table* p;
    void FUN_0098AD90(GFxTextParagraphFormat* const*, unsigned);
    void FUN_00989D30(unsigned size);
};

// Resizes the paragraph-format hash table and reinserts each occupied entry.
// FUNCTION: 0x00989D30
void TableRef::FUN_00989D30(unsigned size)
{
    Table** table = &p;
    TableRef result;
    if (size <= 0) {
        FUN_009151B0(table);
        return;
    }

    unsigned capacity;
    if (size < 8) {
        capacity = 8;
    } else {
        float exponent = (float)log((float)(size - 1));
        exponent = (float)(exponent / 0.6931471824645996);
        exponent = (float)(exponent + 1.0);
        capacity = 1u << (unsigned)exponent;
    }

    result.p = 0;
    result.p = (Table*)GMemory::Alloc(capacity * sizeof(Entry) + 8);
    result.p->count = 0;
    result.p->mask = capacity - 1;
    for (unsigned i = 0; i < capacity; ++i)
        result.p->entries[i].next = -2;

    if (*table) {
        unsigned mask = (*table)->mask;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* entry = &(*table)->entries[i];
            if (entry->next != -2) {
                FormatHash hash;
                result.FUN_0098AD90(&entry->format, hash.FUN_009A0770(entry->format));
                if (entry->format)
                    entry->format->unk8->release(entry->format, 0);
                entry->next = -2;
            }
        }
        GMemory::Free(*table);
    }
    *table = result.p;
    result.p = 0;
    FUN_009151B0(&result.p);
}

