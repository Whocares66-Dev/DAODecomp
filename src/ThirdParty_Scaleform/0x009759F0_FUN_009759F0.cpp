#include "GFxFontResource.h"  // verified class header (tools/adopt.py)
class GLock { public: void Lock(); void Unlock(); };
class GMemory { public: static void __stdcall Free(void*); };
struct ListOwner; struct Buffer; struct RefCountedObject;
void __fastcall FUN_00974E70(ListOwner*);
void __fastcall FUN_00972AB0(Buffer*);
void __fastcall FUN_00948990(RefCountedObject*);
extern "C" void FUN_00964BB0();
typedef void (__thiscall *RemoveListener)(GFxFontResource*, Listener*);
struct Entry { int key; int unk; GFxFontResource* value; };
struct Table { int unk; unsigned size; Entry entries[1]; };
struct Entry16 { int key; unsigned unk4[3]; };
struct Table16 { int unk; unsigned size; Entry16 entries[1]; };
struct Iterator {
    Table** owner;
    unsigned index;
    Iterator(Table** t, unsigned i): owner(t), index(i) {}
    __forceinline bool IsFinished() const { return !owner || !*owner || index > (*owner)->size; }
    __forceinline void Advance() {
        unsigned mask = (*owner)->size;
        if(index > mask) return;
        ++index;
        while(index <= mask) {
            if((*owner)->entries[index].key != -2) break;
            ++index;
        }
    }
};
__forceinline Iterator Begin(Table** t) {
    if (!*t) return Iterator(0,0);
    unsigned mask=(*t)->size;
    unsigned i=0;
    Entry* e=(*t)->entries;
    do {
        if (e->key != -2) break;
        ++i;
        ++e;
    } while (i <= mask);
    return Iterator(t,i);
}
struct Node { Node* prev; Node* next; };
struct Block { char pad[0x9ec]; Block* next; };
__forceinline void ClearFirstList(char* self) {
    FUN_00974E70((ListOwner*)self);
    Node* head = (Node*)(self+0x30);
    head->prev = head;
    head->next = head;
    FUN_00972AB0((Buffer*)(self+0x20));
}
__forceinline void ReleaseList(Node* list) {
    for (Node* n=list->next; n!=list; n=n->next)
        FUN_00948990(*(RefCountedObject**)((char*)n+0x10));
}
__forceinline void FreeBlocks(Block* b) {
    while (b) {
        Block* next = b->next;
        GMemory::Free(b);
        b = next;
    }
}
// Clears the tables and linked storage under the lock.
// FUNCTION: 0x009759F0
void __fastcall FUN_009759F0(char* self) {
    GLock* lock = (GLock*)(self + 0x9fc);
    lock->Lock();
    ClearFirstList(self);
    Table** table=(Table**)(self+0x8e8);
    for(Iterator it=Begin(table); !it.IsFinished(); it.Advance())
        reinterpret_cast<RemoveListener>(&FUN_00964BB0)((*it.owner)->entries[it.index].value, (Listener*)(self+4));
    if (*table) {
        unsigned mask=(*table)->size;
        for(unsigned i=0; i<=mask; ++i) {
            Entry& e=(*table)->entries[i];
            if(e.key!=-2) e.key=-2;
        }
        GMemory::Free(*table);
        *table = 0;
    }
    ReleaseList((Node*)(self+0x8fc));
    FreeBlocks(*(Block**)(self+0x8ec));
    *(int*)(self+0x8ec)=0;
    *(int*)(self+0x8f0)=0;
    *(int*)(self+0x8f4)=0x7f;
    *(int*)(self+0x8f8)=0;
    Table16** t=(Table16**)(self+0x904);
    if (*t) {
        unsigned mask=(*t)->size;
        for(unsigned i=0; i<=mask; ++i) {
            Entry16& e=(*t)->entries[i];
            if(e.key!=-2) e.key=-2;
        }
        GMemory::Free(*t);
        *t = 0;
    }
    lock->Unlock();
}
