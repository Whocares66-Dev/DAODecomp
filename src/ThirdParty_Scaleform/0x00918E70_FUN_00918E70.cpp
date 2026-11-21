#include <windows.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)

struct GMemory { static void __stdcall Free(void* ptr); };
struct StrNode { int unk0, unk4; LONG refs; };
struct Entry { int hash; StrNode* key; int flag; GFxResource* res; };
struct Table { int unk0; int mask; Entry entries[1]; };
// Releases occupied hash entries, frees the table, and clears its pointer.
// FUNCTION: 0x00918E70
void __fastcall FUN_00918E70(Table** self)
{
    if (*self) {
        unsigned mask = (*self)->mask;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* p = &(*self)->entries[i];
            if (p->hash != -2) {
                if (p->flag == 0 && p->res)
                    p->res->Release();
                StrNode* k = p->key;
                if (InterlockedExchangeAdd(&k->refs, -1) - 1 == 0)
                    GMemory::Free(k);
                p->hash = -2;
            }
        }
        GMemory::Free(*self);
        *self = 0;
    }
}
