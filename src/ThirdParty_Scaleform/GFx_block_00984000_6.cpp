#include <string.h>
#include <ctype.h>
#include <intrin.h>

struct Entry { int unk0; unsigned length; int pad08[5]; unsigned start; };
struct RangeArray {
    Entry** data; int size;
    __forceinline Entry* At(const int& i) const { return data[i]; }
};
__forceinline int Compare(Entry* const& entry, const unsigned& value) {
    unsigned start = entry->start;
    return (value < start || !(value < entry->length + start)) ? (int)(start - value) : 0;
}
// Finds the insertion index using interval containment and signed start-distance comparison.

struct Buffer {
    int pad[6];
    void* data;
    unsigned int capacity;
    unsigned int length;
    void Append(const void* source, unsigned int count);
};
namespace GMemory { void* __stdcall Realloc(void* ptr, unsigned int newSize); }

// Appends UTF-16 data, growing the buffer when required.

typedef unsigned short wint_t;
extern "C" int __cdecl _towlower(int);
int FUN_00985740(const char*, const char*, int);

struct State {
    const char* unk0;
    const char* unk4;
    const char* unk8;
    unsigned unkC;
};

__forceinline int IsHex(int c) { return isxdigit(c); }
__forceinline int IsDigit(int c) { return isdigit(c); }
__forceinline int Lower(int c) { return _towlower(c); }

// Decodes an XML character entity at the current position.

struct RefObject { int unk0, unk4; void (__thiscall **unk8)(RefObject*); };
struct Value { int unk0, unk4; RefObject* unk8; };
// Copies three fields, invoking the referenced object's callback when present.

int __cdecl iswalnum(unsigned int);
unsigned int __stdcall FUN_0090E7B0(char**);
struct StreamCursor {
 char* cur; char* buf; char* end; unsigned int result; bool flag;
 void FUN_00986310(); void Advance();
 __forceinline void step() { cur=buf; if(flag && *buf=='&') FUN_00986310(); else if(buf<end) result=FUN_0090E7B0(&buf); }
 __forceinline unsigned int GetChar() const { return result; }
 __forceinline bool AtEnd() const { return cur>=end; }
};
struct Parser { int state; StreamCursor cursor; void FUN_00986F40(); void FUN_00987050(); };
// Parses an attribute name and quoted value.

// From src/ThirdParty_Scaleform/0x00985290_FUN_00985290.cpp
// FUNCTION: 0x00985290
int __cdecl FUN_00985290(RangeArray* ranges, unsigned* point)
{
    int index = 0;
    int remaining = ranges->size;
    if (remaining > 0) {
        Entry** data = ranges->data;
        unsigned value = *point;
        do {
            int half = remaining >> 1;
            int at = half + index;
            Entry* entry = data[at];
            unsigned start = entry->start;
            if (Compare(entry, value) < 0) {
                index = half + index + 1;
                remaining = remaining + (-1 - half);
            } else {
                remaining = half;
            }
        } while (remaining > 0);
    }
    return index;
}

// From src/ThirdParty_Scaleform/0x009857F0_FUN_009857F0.cpp
// FUNCTION: 0x009857F0
void Buffer::Append(const void* source, unsigned int count) {
    unsigned int needed = length + count;
    if (needed <= capacity) {
    } else {
        capacity = capacity + count;
        data = GMemory::Realloc(data, capacity * 2);
    }
    memcpy((char*)data + length * 2, source, count * 2);
    length += count;
}

// From src/ThirdParty_Scaleform/0x00986310_FUN_00986310.cpp
// FUNCTION: 0x00986310
unsigned __fastcall FUN_00986310(State* state)
{
    if (state->unk0 < state->unk8) {
        state->unk4 = state->unk0;
        if (*state->unk4 == '&') {
            ++state->unk4;
            if (state->unk4 + 5 <= state->unk8) {
                if (!FUN_00985740(state->unk4, "quot;", 5)) {
                    state->unk4 += 5;
                    state->unkC = '"';
                    goto done;
                }
                if (!FUN_00985740(state->unk4, "apos;", 5)) {
                    state->unk4 += 5;
                    state->unkC = '\'';
                    goto done;
                }
                if (!FUN_00985740(state->unk4, "nbsp;", 5)) {
                    state->unk4 += 5;
                    state->unkC = 0xa0;
                    goto done;
                }
            }
            if (state->unk4 + 4 <= state->unk8 && !FUN_00985740(state->unk4, "amp;", 4)) {
                state->unk4 += 4;
                state->unkC = '&';
                goto done;
            }
            if (state->unk4 + 3 <= state->unk8) {
                if (!FUN_00985740(state->unk4, "lt;", 3)) {
                    state->unk4 += 3;
                    state->unkC = '<';
                    goto done;
                }
                if (!FUN_00985740(state->unk4, "gt;", 3)) {
                    state->unk4 += 3;
                    state->unkC = '>';
                    goto done;
                }
            }
            if (state->unk4 + 2 <= state->unk8 && *state->unk4 == '#') {
                ++state->unk4;
                unsigned value = 0;
                if ((wint_t)Lower(*state->unk4 == 'x')) {
                    ++state->unk4;
                    while (state->unk4 < state->unk8 && *state->unk4 != ';') {
                        if (!IsHex(*state->unk4)) {
                            value = -1;
                            break;
                        }
                        value <<= 4;
                        unsigned c = Lower(*state->unk4);
                        if ((unsigned char)(c - '0') <= 9)
                            value |= c & 15;
                        else if ((unsigned char)(c - 'a') <= 5)
                            value |= (((signed char)c - 1) & 15) + 10;
                        ++state->unk4;
                    }
                } else {
                    if (!IsDigit(*state->unk4)) {
                        value = -1;
                    } else {
                        while (state->unk4 < state->unk8 && *state->unk4 != ';') {
                            if (!IsDigit(*state->unk4)) {
                                value = -1;
                                break;
                            }
                            value = value * 10 + *state->unk4++ - '0';
                        }
                    }
                }
                while (state->unk4 < state->unk8 && *state->unk4 != ';')
                    ++state->unk4;
                if (*state->unk4 == ';')
                    ++state->unk4;
                if (value != -1)
                    state->unkC = value;
            }
        }
    done:
        return state->unkC;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x009869A0_FUN_009869A0.cpp
// FUNCTION: 0x009869A0
Value* __fastcall FUN_009869A0(Value* self, void*, const Value* other) {
    self->unk0 = other->unk0;
    self->unk4 = other->unk4;
    RefObject* p = other->unk8;
    if (p) p->unk8[0](p);
    self->unk8 = other->unk8;
    return self;
}

// From src/ThirdParty_Scaleform/0x00987050_FUN_00987050.cpp
// FUNCTION: 0x00987050
void Parser::FUN_00987050() {
 if(state==7) {
  FUN_00986F40();
  while(!cursor.AtEnd()) {
   if(!iswalnum(cursor.GetChar()) || cursor.GetChar()=='=') break;
   cursor.step();
  }
  if(!cursor.AtEnd()) {
   if(cursor.GetChar()=='=') {cursor.Advance(); FUN_00986F40(); state=8;}
   else {if(cursor.GetChar()=='/' || cursor.GetChar()=='>') goto done; state=1; return;}
  } else {state=1; return;}
 } else if(state!=8) goto finish;
 {
 unsigned int quote=cursor.GetChar();
 if(quote=='"' || quote=='\'') {
  do {cursor.step();} while(!cursor.AtEnd() && cursor.GetChar()!=quote);
  if(!cursor.AtEnd()) {cursor.Advance(); FUN_00986F40(); if(cursor.GetChar()=='>' || cursor.GetChar()=='/') goto done; state=7; return;}
 }
 }
error:
 state=1; return;
done:
 state=9;
finish: _ReadWriteBarrier();
}
