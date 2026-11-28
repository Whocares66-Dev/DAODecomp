#include <intrin.h>
#include <string.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct EntryData
{
    int refs;
    char active;
};
struct Entry
{
    EntryData *data;
    int value;
};
struct Array
{
    Entry *entries;
    int size;
    void FUN_00924580(int);
};
struct State
{
    char pad[0x67c];
    Array array;
};
// Removes inactive entries from the array.
// FUNCTION: 0x009B3F90
void __fastcall FUN_009B3F90(State *state)
{
    int count = state->array.size;
    for (int i = count - 1; i >= 0; --i)
    {
        Array *a = &state->array;
        Entry *e = &a->entries[i];
        if (e->value)
        {
            if (!e->data->active)
            {
                EntryData *p = e->data;
                if (p && --p->refs == 0)
                    GMemory::Free(p);
                e->data = 0;
                e->value = 0;
            }
        }
        if (!e->value)
        {
            if (a->size == 1)
                a->FUN_00924580(0);
            else
            {
                Entry *current = a->entries + i;
                _ReadWriteBarrier();
                EntryData *p = current->data;
                if (p && --p->refs == 0)
                    GMemory::Free(p);
                int n = a->size - i - 1;
                Entry *dest = a->entries + i;
                memmove(dest, dest + 1, n * sizeof(Entry));
                --a->size;
            }
        }
    }
}
