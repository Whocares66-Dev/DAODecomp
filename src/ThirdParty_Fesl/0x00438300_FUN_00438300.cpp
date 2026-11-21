#include <string.h>
struct FeslKey { int a, b; };
struct FeslEntry {
    virtual void unk00();
    virtual const char* unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual FeslKey* unk10();
};
struct FeslNode { FeslNode* next; FeslNode* prev; FeslEntry entry; };
struct FeslContainer {
    int unk0;
    FeslNode head;
    FeslEntry* FUN_00438300(const char*, int, int);
};
// Finds the entry with the given key and name in the list.
// FUNCTION: 0x00438300
FeslEntry* FeslContainer::FUN_00438300(const char* name, int a, int b) {
    if (!name || !*name) return 0;
    for (FeslNode* p = head.next; p != &head; p = p->next) {
        FeslEntry* entry = &p->entry;
        volatile FeslKey* key = entry->unk10();
        if (key->a == a && key->b == b && strcmp(name, entry->unk04()) == 0)
            return &p->entry;
    }
    return 0;
}



