#include <intrin.h>
struct ScaleformObj { char pad[0x14d]; unsigned char flags; void FUN_00990B50(); };
void __fastcall FUN_00990B30(unsigned char*);
struct S { char pad[0x9c]; ScaleformObj* obj; char pad2[0x24]; unsigned short flags; };
// Updates flags on the associated Scaleform object.
// FUNCTION: 0x0092AC80
void __fastcall FUN_0092AC80(S* p) {
 unsigned char b = p->flags & 1;
 bool active = b && (!(p->obj->flags & 8) || !(p->obj->flags & 4));
 _ReadWriteBarrier();
 if (active) FUN_00990B30((unsigned char*)p->obj); else p->obj->flags &= 0xfe;
 if (b) p->obj->FUN_00990B50(); else p->obj->flags &= 0xfd;
 p->flags |= 0x2000;
}

