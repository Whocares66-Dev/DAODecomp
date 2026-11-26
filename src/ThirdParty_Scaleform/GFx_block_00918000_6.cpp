#include <windows.h>

class GFxMovieDefImpl {
public:
    int pad0[7];
    struct {
        int pad0[4];
        struct {
            virtual void vf00();
            virtual void vf04();
            virtual void vf08();
            virtual void vf0C();
            virtual void vf10();
            virtual void vf14();
            virtual void vf18();
            virtual void vf1C();
            virtual void vf20();
            virtual void vf24();
            virtual void vf28();
            virtual void vf2C();
            virtual void vf30();
            virtual void vf34();
            virtual void vf38();
        } *unk10;
    } *unk1C;
    void FUN_00918580();
};

// Forwards to the virtual function at slot 0x38.

struct TableData { int unk0; unsigned mask; };
class Table {
public:
    TableData* table;
    unsigned FUN_00918C50(const unsigned* key, unsigned bucket);
    unsigned FUN_00918FC0(const unsigned* key);
};
// Hashes the four key bytes and searches the selected bucket.

namespace GMemory { void __stdcall Free(void*); }
struct Node { char pad[32]; Node* next; };
struct Ref { char pad[8]; LONG count; };
struct Entry { void* data; char pad4[8]; Ref* ref; char pad10[8]; Entry* next; void FUN_009116F0(int); };
struct Callback { virtual void f0(); virtual void f1(); virtual void f2(int); };
struct Item { Callback* callback; int value; int pad; Item* next; };
struct Owner { virtual void f0(); virtual void f1(); };
struct Other;
struct OtherCallbacks { void* unk0; void (__fastcall *release)(Other*, int); };
struct Other { int unk0; int unk4; OtherCallbacks* callbacks; };
struct Item2 { int pad; Other* value; int pad8; Item2* next; };
struct State { Node* head; int pad; Entry* entries; int padc; Item2* items2; int pad14; Item* items; void FUN_0091B6B0(); };
// Clears the linked lists and releases their associated objects.

// From src/ThirdParty_Scaleform/0x00918580_FUN_00918580.cpp
// FUNCTION: 0x00918580
void GFxMovieDefImpl::FUN_00918580()
{
    unk1C->unk10->vf38();
}

// From src/ThirdParty_Scaleform/0x00918FC0_FUN_00918FC0.cpp
// FUNCTION: 0x00918FC0
unsigned Table::FUN_00918FC0(const unsigned* key)
{
    TableData* t = table;
    if (!t) return -1;
    unsigned i = 4;
    unsigned h = 0x1505;
    do {
        --i;
        h = h * 0x1003f + ((const unsigned char*)key)[i];
    } while (i > 0);
    return FUN_00918C50(key, t->mask & h);
}

// From src/ThirdParty_Scaleform/0x0091B6B0_FUN_0091B6B0.cpp
// FUNCTION: 0x0091B6B0
void State::FUN_0091B6B0() {
 Node* p = head;
 InterlockedExchange((LONG*)&head, 0);
 while (p) p = p->next;
 while (entries) { Entry* e = ((Entry* volatile&)entries); Entry* current = ((Entry* volatile&)entries); entries = current->next; Ref* ref = e->ref; if (InterlockedExchangeAdd(&ref->count,-1)-1 == 0) GMemory::Free(ref); e->FUN_009116F0(0); if(e->data) GMemory::Free(e->data); }
 while(items) { Item* i=((Item* volatile&)items); Item* current=((Item* volatile&)items); items=current->next; if(i->callback) i->callback->f2(i->value); }
 while(items2) { Item2* i=((Item2* volatile&)items2); Item2* current=((Item2* volatile&)items2); items2=current->next; Other* value = i->value; if(value) value->callbacks->release(value,0); }
}
