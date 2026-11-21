#include <string.h>
struct RefObj { int unk0, unk4, unk8, unkC; unsigned unk10; void FUN_009802B0(); };
struct Record { const char* text; char value; char pad[3]; bool flag; };
extern Record DAT_00C19850[];
void FUN_0097E1A0();
void FUN_0097EB00();
RefObj* __fastcall FUN_00980310(unsigned**, void*, const char*, int, unsigned);
struct Pair { RefObj** first; char* second; };
__forceinline void Release(RefObj* p) { --p->unkC; if (p->unkC == 0) p->FUN_009802B0(); }
__forceinline RefObj* MakeEntry(unsigned** strings, const char* text, int length, unsigned flags) { return ((RefObj* (__thiscall *)(unsigned**, const char*, int, unsigned))FUN_00980310)(strings, text, length, flags); }
// Populates a table from the built-in string records.
// FUNCTION: 0x0097F310
void FUN_0097F310(char* arg) {
    unsigned** strings = (unsigned**)(arg + 0x23c);
    unsigned** table = (unsigned**)(arg + 0x298);
    if (!*table || **table <= 0x83)
        ((void (__thiscall *)(unsigned**, unsigned))FUN_0097E1A0)(table, 0x83);
    Record* rec = DAT_00C19850;
    if (rec->text) {
        RefObj* entry;
        Pair pair = { &entry, (char*)&arg };
        do {
            entry = MakeEntry(strings, rec->text, strlen(rec->text), (rec->flag ? 0x10000000 : 0) | 0x20000000);
            ++entry->unkC;
            *(char*)&arg = rec->value;
            ((void (__thiscall *)(unsigned**, Pair*, unsigned))FUN_0097EB00)(table, &pair, entry->unk10);
            Release(entry);
            ++rec;
        } while (rec->text);
    }
}



