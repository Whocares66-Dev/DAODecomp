#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
typedef unsigned int uint;
struct Word { uint value; };
struct Color { uint value; };
struct FUN_00922FC0_Object { Word* FUN_00922FC0(Word*); Color* FUN_00923000(Color*); };
struct Stub9DBE60 { bool Check() const; };
void __fastcall FUN_00924950(int*);
struct Entry { unsigned short a,b,c; unsigned short x:3, bit3:1, x2:6, bit10:1, bit11:1, bit12:1, bit13:1, bit14:1, bit15:1; };
struct Ref { int count; };
struct Obj;
struct ObjVTable { void (__fastcall *add)(Obj*); void (__fastcall *release)(Obj*, int); };
struct Obj { int a,b; ObjVTable* vt; };
struct State { Entry* begin; Entry* end; uint* cursor; Stub9DBE60 check; char pad[0x30-0x0d]; FUN_00922FC0_Object opts; char pad2[11]; unsigned char flags; char pad3[3]; uint current, base, color; int* ref; Obj* obj; uint mode; };
// Updates the current state from the next entry and its optional values.
// FUNCTION: 0x009B0550
void __fastcall FUN_009B0550(State* s) {
 if (s->obj) s->obj->vt->release(s->obj,0);
 s->obj=0;
 _ReadWriteBarrier();
 if (s->begin && s->begin < s->end) {
  if (((unsigned char)((s->begin->bit14 != 0) << 7))) {
   if (((unsigned char)((s->begin->bit13 != 0) << 7))) {
    int* p=(int*)*s->cursor;
    if(p) ++*p;
    if(s->ref) FUN_00924950(s->ref);
    s->ref=p; _ReadWriteBarrier(); ++s->cursor;
   }
   if (((unsigned char)((s->begin->bit12 != 0) << 7))) { uint v=*s->cursor; s->current=v; s->base=v; s->cursor++; }
   if (((unsigned char)((s->begin->bit11 != 0) << 7))) {
    Obj* p=(Obj*)*s->cursor;
    if(p) p->vt->add(p);
    if(s->obj) s->obj->vt->release(s->obj,0);
    s->obj=p; _ReadWriteBarrier(); ++s->cursor;
   }
  }
  if (((unsigned char)((s->begin->bit10 != 0) << 7))) { s->mode=1; s->color=s->current; } else s->mode=0;
  if (!s->check.Check()) {
   s->current=s->base;
   if (!((s->begin->c & 0xf000u) > 0u) && !(((unsigned char)((s->begin->bit3 != 0) << 7)))) return;
   union { Word w; Color c; } tmp;
   if(s->flags & 0x10) s->current=s->opts.FUN_00922FC0(&tmp.w)->value;
   if(s->flags & 7) s->mode=s->flags & 7;
   _ReadWriteBarrier();
   if(s->flags & 0x20) { s->color=s->opts.FUN_00923000(&tmp.c)->value; return; }
   s->color=s->current;
  } else {
   if (((unsigned char)((s->begin->bit10 != 0) << 7))) {
    s->mode=1;
    s->color=s->current;
   }
  }
 }
}
