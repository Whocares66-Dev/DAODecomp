#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

unsigned int __stdcall FUN_0090E7B0(char**);
struct ParserState {
 char* current; char* next; char* end; unsigned int character; bool entities;
 void FUN_00986310();
 __forceinline void Advance() {
  current = next;
  if (entities && *next == '&') FUN_00986310();
  else if (next < end) character = FUN_0090E7B0(&next);
 }
};
struct Buffer {
 int unk0; ParserState state; char* data; unsigned int capacity; unsigned int used;
 void Append(const void*, unsigned int);
 void Write(unsigned int);
};
struct Parser : Buffer {
 void FUN_00986F40();
 bool FUN_00988AB0(char**, unsigned int*);
};
// Reads a quoted attribute value, expanding entity references.

struct Ref { int pad[2]; LONG count; };
struct UnknownRef { int pad[2]; void (__thiscall **vtable)(UnknownRef*); };
class GFxTextFormat : public GRefCountBaseImpl {
public:
    Ref *unk10, *unk14;
    UnknownRef *unk18;
    int *unk1C;
    unsigned unk20;
    short unk24;
    unsigned short unk26;
    unsigned char unk28;
    unsigned short unk2A;
    GFxTextFormat(const GFxTextFormat&) throw();
};
// Copies a text format and increments its referenced objects.

class GRefCountBaseImpl;
struct RefOps { void (__thiscall *addRef)(GRefCountBaseImpl*); void (__fastcall *release)(GRefCountBaseImpl*, int); };

class GFxTextParagraphFormat : public GRefCountBaseImpl {};
struct FormatRef {
 GFxTextParagraphFormat* p;
 __forceinline FormatRef(GFxTextParagraphFormat* q) : p(q) { if(p) p->AddRef(); }
 __forceinline ~FormatRef() throw() { if(p) p->Release(); }
 __forceinline void assign(GFxTextParagraphFormat*& out) const throw() { if(p) p->AddRef(); if(out) out->Release(); out=p; }
};
struct Value { int next; unsigned bucket; GFxTextParagraphFormat* format; void FUN_009869A0(const Value*); };
struct Table { unsigned count, mask; Value entries[1]; };

struct TableRef { Table* p; void FUN_00989D30(unsigned); void FUN_0098B390(GFxTextParagraphFormat* const*, unsigned); };
// Inserts a paragraph format into the hash table.

// From src/ThirdParty_Scaleform/0x00989810_FUN_00989810.cpp
// FUNCTION: 0x00989810
GFxTextFormat::GFxTextFormat(const GFxTextFormat& other) throw() {
    unk10 = other.unk10;
    InterlockedExchangeAdd(&unk10->count, 1);
    unk14 = other.unk14;
    InterlockedExchangeAdd(&unk14->count, 1);
    UnknownRef* p = other.unk18;
    if (p) p->vtable[0](p);
    unk18 = other.unk18;
    int* q = other.unk1C;
    if (q) ++*q;
    unk1C = other.unk1C;
    unk20 = other.unk20;
    unk24 = other.unk24;
    unk26 = other.unk26;
    unk28 = other.unk28;
    unk2A = other.unk2A;
    SetRefCountMode(1);
}
