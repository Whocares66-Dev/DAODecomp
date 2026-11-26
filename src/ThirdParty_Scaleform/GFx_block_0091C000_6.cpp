#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct GLock { void Lock(); void Unlock(); };
struct StringData { unsigned length; int unk4, unk8; unsigned char text[1]; };
struct HashEntry { StringData* value; };
struct HashData { int unk0; unsigned mask; };
struct GHash { HashData* table; int FUN_00918A20(StringData***, unsigned); };
struct HashTable { HashData* table; void FUN_0091D220(HashEntry*, unsigned char*); void FUN_00918EF0(); };
struct Node { char pad[12]; HashEntry entry; int unk10; unsigned index; Node* next; };
struct NodeList { Node* head; };
struct Inner { char pad[0xa8]; NodeList list; };
struct Mid { char pad[0x1c]; Inner* inner; };
struct Owner { char pad[0x10]; Mid* mid; char pad14[0x2c]; void** items; unsigned count; int unk48; GLock lock; };
struct GFxMovieDefImpl;
struct Callback { virtual void unused(); virtual void visit(GFxMovieDefImpl*, void*, const unsigned char*); };
struct GFxMovieDefImpl { char pad[0x1c]; Owner* owner; void FUN_0091D6B0(Callback*); };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct HashArgs { unsigned length; const unsigned char* text; };
__forceinline unsigned Hash(HashArgs a) { return FUN_0090F100(a.text, a.length, 0x1505); }
__forceinline Node* First(NodeList* list) { return list->head; }
// Visits each distinct named resource in the movie's list.

struct RefData { int unk0, unk4; LONG unk8; };
struct GFxResourceFileInfo : GRefCountBaseImpl {
    int unk10, unk14;
    RefData* unk18;
    GFxResourceFileInfo(const GFxResourceFileInfo& other) : GRefCountBaseImpl() {
        unk18 = other.unk18;
        InterlockedExchangeAdd(&unk18->unk8, 1);
        unk10 = other.unk10;
        unk14 = other.unk14;
    }
    virtual ~GFxResourceFileInfo() throw();
};
int** __fastcall FUN_0090F280(int**) throw();
struct GFxImageFileInfo : GFxResourceFileInfo {
    short unk1C, unk1E;
    int unk20;
    int* unk24;
    GFxImageFileInfo(const GFxImageFileInfo&);
    virtual ~GFxImageFileInfo() throw();
};
// Copies the resource fields and initializes the image-specific shared pointer.

class GFxCharacter {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    int pad04[8];
    GFxCharacter* unk24;
    void FUN_0091FBF0();
};

// Forwards to the object at offset 0x24's virtual slot 0x54.

class GFxASCharacter {
public:
    int pad0[35];
    unsigned short flags8C;
    unsigned FUN_0091FCE0();
};

// From src/ThirdParty_Scaleform/0x0091D6B0_FUN_0091D6B0.cpp
// FUNCTION: 0x0091D6B0
void GFxMovieDefImpl::FUN_0091D6B0(Callback* callback) {
 NodeList* list = &owner->mid->inner->list;
 Node* node = *(Node* volatile*)list;
 if (node) {
  HashTable hash = { 0 };
  do {
   GLock* lock = &owner->lock;
   lock->Lock();
   if (node->index >= owner->count) { lock->Unlock(); break; }
   void* item = owner->items[node->index];
   lock->Unlock();
   HashEntry* entry = &node->entry;
   StringData** key = &node->entry.value;
   bool found = false;
   if (hash.table) {
    StringData* str = *key;
    HashArgs a = { str->length & 0x7fffffff, str->text };
    unsigned h = Hash(a);
    unsigned bucket = h & hash.table->mask; int index = ((GHash*)&hash)->FUN_00918A20(&key, bucket);
    if (index >= 0 && hash.table && (unsigned)index <= hash.table->mask) found = true;
   }
   if (!found) {
    if (item) callback->visit(this, item, entry->value->text);
    unsigned char value = 1;
    hash.FUN_0091D220(entry, &value);
   }
   node = node->next;
  } while (node);
  hash.FUN_00918EF0();
 }
}

// From src/ThirdParty_Scaleform/0x0091DA80_FUN_0091DA80.cpp
// FUNCTION: 0x0091DA80
GFxImageFileInfo::GFxImageFileInfo(const GFxImageFileInfo& other) : GFxResourceFileInfo(other) {
    FUN_0090F280(&unk24);
    unk1C = other.unk1C;
    unk1E = other.unk1E;
    unk20 = other.unk20;
}

// From src/ThirdParty_Scaleform/0x0091FBF0_FUN_0091FBF0.cpp
// FUNCTION: 0x0091FBF0
void GFxCharacter::FUN_0091FBF0() {
    unk24->Slot54();
}

// From src/ThirdParty_Scaleform/0x0091FCE0_FUN_0091FCE0.cpp
// FUNCTION: 0x0091FCE0
unsigned GFxASCharacter::FUN_0091FCE0()
{
    return (flags8C >> 12) & 1;
}
