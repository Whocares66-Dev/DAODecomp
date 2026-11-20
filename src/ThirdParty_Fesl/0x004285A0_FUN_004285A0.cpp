#include <stdio.h>
typedef struct { void FUN_00424690(const char*, const char*); void FUN_00424580(const char*, unsigned); } FeslContext;

struct Entry { char unk0[64]; unsigned unk40; };
// Writes indexed keys and rank orders and their counts.
// FUNCTION: 0x004285A0
void __stdcall FUN_004285A0(FeslContext* object, Entry* entries, unsigned count)
{
    int storage[8];
    char* buffer = (char*)storage;
    for (unsigned i = 0; i < count; ++i, ++entries) {
        sprintf(buffer, "keys.%d", i);
        object->FUN_00424690(buffer, entries->unk0);
        sprintf(buffer, "rankOrders.%d", i);
        object->FUN_00424580(buffer, entries->unk40);
    }
    object->FUN_00424580("keys.[]", count);
    object->FUN_00424580("rankOrders.[]", count);
}


