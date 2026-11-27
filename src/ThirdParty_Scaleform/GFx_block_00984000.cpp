#include <string.h>
#include <ctype.h>

int __cdecl _iswspace(unsigned int c);
int isdigit(int);

struct EntryValue { const char* text; int pad[3]; unsigned hash; };
struct Entry { int next; EntryValue* value; int pad[4]; };
struct TableData { int pad; unsigned mask; Entry entries[1]; };
struct Table { TableData* data; unsigned FUN_00984160(const char**, unsigned); };
// Finds an entry in a hash chain by its string key.

struct GASValue;
struct State { void* unk0; void* unk4; unsigned char unk8; };
void __fastcall FUN_00980BF0(State*);
struct Interface;
struct InterfaceVtable { void* unk0; void* unk4; int (__thiscall *type)(Interface*); void* pad[11]; GASValue* (__thiscall *value)(Interface*, State*); };
struct Interface { InterfaceVtable* vtable; };
struct Object;
struct Dispatch { void (__thiscall *addref)(Object*); };
struct Object { int unk0; int unk4; Dispatch* unk8; int unkC; Interface iface; };
struct GASValue {
 unsigned char type; char pad[3]; Object* object; int unk8;
 void FUN_00983360();
 void FUN_00983ED0(const GASValue*);
 void FUN_00984200(Object*);
};
// Assigns an object or copies the value exposed by its interface.

struct Source {
    virtual void vf00();
    virtual void vf04();
    virtual unsigned vf08();
};
struct Target {
    void FUN_00983EA0(Source*);
    void FUN_00984200(Source*);
    void FUN_00984280(Source*);
};
// Dispatches a source to one of two handlers based on its type.

struct StringData { char pad[12]; char text[1]; };
struct Unnamed00984DB0 {
    char pad[0x40];
    StringData* unk40;
    StringData* unk44;
    int unk48, unk4C, unk50;
    char unk54;
    int FUN_00984DB0(const Unnamed00984DB0& other);
};
// Compares two sets of strings and associated fields.

struct FUN_00984E60_object {
    int pad0[8];
    unsigned int value;
    unsigned int pad24;
    unsigned short pad28;
    unsigned short flags;
    void Set(unsigned char value);
};

// Updates the top byte of the value and marks a flag.

// Calls FUN_009A0690 with the argument on the stack and this in ecx, then sets bit 0x40 of the word at +0x2a.
struct Obj0984 {
    void FUN_009A0690(int a);
    void FUN_00984EA0(int a);
    char pad0[0x2a];
    unsigned short flags2a;
};

typedef struct {
    char pad0[0x10];
    void* unk10;
    short unk14, unk16, unk18, unk1A, unk1C;
    char pad1E[2];
    int unk20, unk24;
    char unk28, pad29;
    short unk2A;
    char FUN_009A0340(void*);
    int FUN_00984EC0(void*);
} Fields;
// Compares the fields and associated value of two objects.

__forceinline bool IsDigit(int c) { return isdigit(c) != 0; }
// Parses a signed decimal integer from a bounded character sequence.

// From src/ThirdParty_Scaleform/0x00984160_FUN_00984160.cpp
// FUNCTION: 0x00984160
unsigned Table::FUN_00984160(const char** key, unsigned index) {
    TableData* table = data;
    unsigned result = index;
    Entry* entry = &table->entries[result];
    if (entry->next == -2 || (entry->value->hash & table->mask) != index) return -1;
    do {
        if ((entry->value->hash & table->mask) == index && strcmp(entry->value->text, *key) == 0) return result;
        result = entry->next;
        if (result == -1) return -1;
        entry = &table->entries[result];
    } while (true);
}

// From src/ThirdParty_Scaleform/0x00984E60_FUN_00984E60.cpp
// FUNCTION: 0x00984E60 FUN_00984E60_object::Set
void FUN_00984E60_object::Set(unsigned char value) {
    flags |= 0x400;
    this->value = (value << 24) | (this->value & 0x00ffffff);
}

// From src/ThirdParty_Scaleform/0x00984EA0_FUN_00984EA0.cpp
// FUNCTION: 0x00984EA0
void Obj0984::FUN_00984EA0(int a) {
    FUN_009A0690(a);
    flags2a |= 0x40;
}

// From src/ThirdParty_Scaleform/0x00984EC0_FUN_00984EC0.cpp
// FUNCTION: 0x00984EC0
int Fields::FUN_00984EC0(void* other) {
    Fields* b = (Fields*)other;
    if (unk2A == b->unk2A && unk14 == b->unk14 &&
        unk16 == b->unk16 && unk18 == b->unk18 &&
        unk1A == b->unk1A && unk1C == b->unk1C &&
        FUN_009A0340(b->unk10) && unk20 == b->unk20 &&
        unk28 == b->unk28 && unk24 == b->unk24)
        return 1;
    return 0;
}

// From src/ThirdParty_Scaleform/0x009851A0_FUN_009851A0.cpp
// FUNCTION: 0x009851A0
int FUN_009851A0(int value)
{
    return value / 20;
}
