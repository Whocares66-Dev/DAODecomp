#include <string.h>

struct Entry
{
    int value;
    int pad[15];
    int key;
};
struct Array
{
    int pad[12];
    Entry **first;
    Entry **volatile last;
};
struct Lookup
{
    Array *array;
};
// Searches the wrapped array for an entry with the given key.

namespace NXU
{
typedef struct
{
    int pad0[10];
    const char *name;
    int pad2c[19];
    void *value;
} Entry;
typedef struct
{
    int pad0[16];
    Entry **first;
    Entry **volatile last;
} Collection;
class CustomCopy
{
  public:
    Collection *collection;
    void *FUN_008BC750(const char *name);
};
} // namespace NXU
// Searches collection entries by name and returns the associated value at
// +0x78.

// Finds the element whose key (+0x30) equals the argument and returns its first
// dword, else 0.

struct Shape30
{
    void *first;
    char pad4[0x2c];
    int key;
};

struct Owner
{
    char pad0[0x50];
    Shape30 **begin;
    Shape30 **end;
};

struct Holder
{
    Owner *owner;
    void *FUN_008BC8C0(int key);
};

// From src/ThirdParty_PhysX/0x008BC700_FUN_008BC700.cpp
// FUNCTION: 0x008BC700
int __fastcall FUN_008BC700(Lookup *self, void *, int key)
{
    Array *a = self->array;
    int result = 0;
    if (a && key)
    {
        unsigned i = 0;
        if (i < (unsigned)(a->last - a->first))
        {
            Entry **p = (Entry * *volatile &)a->first;
            do
            {
                Entry *entry = *p;
                if (entry->key == key)
                {
                    result = entry->value;
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned)(a->last - a->first));
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008BC750_FUN_008BC750.cpp
// FUNCTION: 0x008BC750
void *NXU::CustomCopy::FUN_008BC750(const char *name)
{
    void *result = 0;
    Collection *c = collection;
    if (c && name)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->last - c->first))
        {
            Entry **p = *(Entry * *volatile *)&c->first;
            do
            {
                Entry *entry = *p;
                if (strcmp(entry->name, name) == 0)
                {
                    result = entry->value;
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->last - c->first));
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008BC8C0_FUN_008BC8C0.cpp
// FUNCTION: 0x008BC8C0
void *Holder::FUN_008BC8C0(int key)
{
    void *result = 0;
    int want = key;
    Owner *o = owner;
    if (o != 0 && want != 0)
    {
        unsigned i = 0;
        if (i < (unsigned)(o->end - o->begin))
        {

            Shape30 **p = (Shape30 * *volatile &)o->begin;
            do
            {
                Shape30 *e = *p;
                if (e->key == want)
                {
                    result = e->first;
                    break;
                }
                ++i;
                ++p;

            } while (i < (unsigned)(((int)(Shape30 * *volatile &)o->end - (int)o->begin) >> 2));
        }
    }
    return result;
}
