#include <string.h>
struct FeslEntry { virtual void f0(); virtual const char* f1(); };
struct FeslNode { FeslNode* next; FeslNode* prev; FeslEntry entry; };
struct FeslList { int unk0; FeslNode head; FeslEntry* FUN_00438280(const char* name); };
// Searches the list for an entry whose virtual name matches the supplied string.
// FUNCTION: 0x00438280
FeslEntry* FeslList::FUN_00438280(const char* name) {
    if (!name || !*name) return 0;
    for (FeslNode* p = head.next; p != &head; p = p->next) {
        if (strcmp(name, p->entry.f1()) == 0) return &p->entry;
    }
    return 0;
}
