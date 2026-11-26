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

// From src/ThirdParty_Scaleform/0x00988AB0_FUN_00988AB0.cpp
// FUNCTION: 0x00988AB0
bool Parser::FUN_00988AB0(char** out, unsigned int* length) {
 bool result = false;
 if (unk0 == 8) {
  unsigned int quote = state.character;
  if (quote == '"' || quote == '\'') {
   ParserState* s = &state;
   s->Advance();
   *out = s->current;
   *length = 0;
   bool old = s->entities;
   bool expanded = false;
   s->entities = true;
   if (!old && *s->current == '&') s->FUN_00986310();
   if (s->current < s->end) do {
    if (state.character == quote) break;
    if (s->entities && *s->current == '&') {
     if (!expanded) { used = 0; Append(*out, *length); expanded = true; }
     Write(state.character);
    } else if (expanded) Append(state.current, s->next - s->current);
    else *length += s->next - s->current;
    state.Advance();
   } while (state.current < s->end);
   state.entities = false;
   if (expanded) { *out = data; *length = used; }
   if (state.current >= s->end) unk0 = 1;
   else {
    result = true;
    state.Advance();
    FUN_00986F40();
    if (state.character == '>' || state.character == '/') unk0 = 9;
    else unk0 = 7;
   }
  } else unk0 = 1;
 }
 if (state.current >= state.end) unk0 = 1;
 return result;
}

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

// From src/ThirdParty_Scaleform/0x0098B390_FUN_0098B390.cpp
// FUNCTION: 0x0098B390
void TableRef::FUN_0098B390(GFxTextParagraphFormat* const* value, unsigned hash) {
    volatile int unused = 0;
    if (!p) FUN_00989D30(8);
    else if (p->count * 5 > p->mask * 4 + 4) FUN_00989D30(p->mask * 2 + 2);
    unsigned& bucket = hash;
    bucket &= p->mask;
    ++p->count;
    Table* table = p;
    Value* entry = &table->entries[bucket];
    if (entry->next == -2) {
        GFxTextParagraphFormat* v = *value;
        if (v) v->AddRef();
        entry->next = -1;
        if (v) v->AddRef();
        entry->format = v;
        if (v) v->Release();
    } else {
        unsigned freeIndex = bucket;
        do { freeIndex = (freeIndex + 1) & table->mask; } while (table->entries[freeIndex].next != -2);
        Value* freeEntry = &table->entries[freeIndex];
        if (entry->bucket == bucket) {
            if (freeEntry) freeEntry->FUN_009869A0(entry);
            { FormatRef v(*value); v.assign(entry->format); }
            entry->next = freeIndex;
        } else {
            Value* prev = &table->entries[entry->bucket];
            while (prev->next != bucket) prev = &table->entries[prev->next];
            if (freeEntry) freeEntry->FUN_009869A0(entry);
            prev->next = freeIndex;
            { FormatRef v(*value); v.assign(entry->format); }
            entry->next = -1;
        }
    }
    entry->bucket = bucket;
}
