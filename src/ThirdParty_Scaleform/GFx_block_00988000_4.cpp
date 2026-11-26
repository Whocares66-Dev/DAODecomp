
int __cdecl _iswspace(unsigned int);
unsigned int __stdcall FUN_0090E7B0(char**);
struct Buffer { void Append(const void*, unsigned int); void Write(unsigned int); };
struct ParserState { char* current; char* next; char* end; unsigned int character; bool entities; void FUN_00986310(); };
struct Parser {
 int status; ParserState state; char* data; unsigned int capacity, used; bool whitespace;
 void FUN_00986F40();
 bool FUN_00988D80(char**, unsigned int*);
};
// Reads character data until the next markup delimiter.

namespace GMemory { void __stdcall Free(void*); }
struct Callback;
struct CallbackVtable { void* unk0; void (__fastcall *unk4)(Callback*, int); };
struct Callback { int unk0[2]; CallbackVtable* unk8; };
struct Array { void* unk0; void FUN_00986B80(int); };
struct Data { int unk0[3]; Callback* unkC; Array unk10; };
struct Owner { Data* unk0; Owner& FUN_0098B8D0(Owner&); };
// Transfers ownership, releasing the previously held data.

struct CallbackObject;
struct CallbackTable { void* unk0; void (__fastcall *release)(CallbackObject*, int); };
struct CallbackObject { int unk0, unk4; CallbackTable* unk8; };
struct CallPtr { CallbackObject* p; CallPtr() throw() : p(0) {} ~CallPtr() throw() { if (p) p->unk8->release(p, 0); } };
class GFxTextFormat {
public:
    int unk0, unk4; CallbackTable* unk8; int unkC, unk10, unk14;
    CallPtr unk18; int unk1C, unk20; short unk24; unsigned short unk26; unsigned char unk28; union { unsigned short unk2A; struct { unsigned short padBits:9; unsigned short flag:1; }; };
    GFxTextFormat(const GFxTextFormat&) throw();
    ~GFxTextFormat() throw();
};
struct GFxTextAllocator;
GFxTextAllocator* __fastcall FUN_00989E90(void*);
GFxTextFormat* __fastcall FUN_0098B7D0(void*, void*, GFxTextFormat* volatile);
// Updates the stored format, clearing its referenced object when present.

// From src/ThirdParty_Scaleform/0x00988D80_FUN_00988D80.cpp
// FUNCTION: 0x00988D80
bool Parser::FUN_00988D80(char** out, unsigned int* length) {
 if (status == 3) {
  ParserState* s = &state;
  *out = s->current; *length = 0;
  bool old = s->entities; bool copied = false; s->entities = true;
  if (!old && *s->current == '&') s->FUN_00986310();
  if (s->current < s->end) {
   do {
    if (state.character == '<' && (!s->entities || *s->current != '&')) break;
    if (_iswspace(state.character) && whitespace) {
     if (!copied) { used = 0; ((Buffer*)this)->Append(*out, *length); copied = true; }
     ((Buffer*)this)->Write(' '); FUN_00986F40();
    } else {
     if (s->entities && *s->current == '&') {
      if (!copied) { used = 0; ((Buffer*)this)->Append(*out, *length); copied = true; }
      ((Buffer*)this)->Write(state.character);
     } else if (copied) ((Buffer*)this)->Append(*(char* volatile*)&s->current, s->next - s->current);
     else *length += s->next - s->current;
     s->current = s->next;
     if (s->entities && *s->current == '&') s->FUN_00986310();
     else if (s->current < s->end) s->character = FUN_0090E7B0(&s->next);
    }
   } while (*(char* volatile*)&s->current < s->end);
   if (copied) { *out = data; *length = used; }
  }
  if (s->current < s->end && (state.character != '<' || (s->entities && *state.current == '&'))) status = 1;
  else status |= 0x8000;
  state.entities = false;
 }
 return status != 1;
}

// From src/ThirdParty_Scaleform/0x0098B8D0_FUN_0098B8D0.cpp
// FUNCTION: 0x0098B8D0
Owner& Owner::FUN_0098B8D0(Owner& other) {
    Data* p = unk0;
    if (p != other.unk0 && p) {
        p->unk10.FUN_00986B80(0);
        if (p->unk10.unk0) GMemory::Free(p->unk10.unk0);
        Callback* cb = p->unkC;
        if (cb) cb->unk8->unk4(cb, 0);
        GMemory::Free(p);
    }
    unk0 = other.unk0;
    other.unk0 = 0;
    return *this;
}

// From src/ThirdParty_Scaleform/0x0098BFC0_FUN_0098BFC0.cpp
// FUNCTION: 0x0098BFC0
void __fastcall FUN_0098BFC0(void* self, void*, GFxTextFormat* format) throw() {
    unsigned short bits = format->unk2A; bits >>= 9; if (((unsigned char)bits & 1 ? format->unk18 : CallPtr()).p) {
        GFxTextFormat copy(*format);
        if (copy.unk18.p) copy.unk18.p->unk8->release(copy.unk18.p, 0);
        copy.unk2A |= 0x200;
        copy.unk18.p = 0;
        GFxTextFormat* result = ((GFxTextFormat* (__thiscall *)(void*, GFxTextFormat*))FUN_0098B7D0)(FUN_00989E90(self), &copy);
        CallbackObject** slot = (CallbackObject**)((char*)self + 0x24);
        if (*slot) (*slot)->unk8->release(*slot, 0);
        *slot = (CallbackObject*)result;
    } else {
        GFxTextFormat* result = ((GFxTextFormat* (__thiscall *)(void*, GFxTextFormat*))FUN_0098B7D0)(FUN_00989E90(self), format);
        CallbackObject** slot = (CallbackObject**)((char*)self + 0x24);
        if (*slot) (*slot)->unk8->release(*slot, 0);
        *slot = (CallbackObject*)result;
    }
}
