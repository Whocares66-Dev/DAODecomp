#include <string.h>
namespace Fesl { struct FeslDateTime { int data[3]; FeslDateTime(); FeslDateTime& operator=(const FeslDateTime&); }; }
struct Source { int a,b,c,d; char name[32]; char other[32]; Fesl::FeslDateTime first, second; int value; };
struct Dest { int a,b,c,d; Fesl::FeslDateTime first, second; int value; char other[32], name[32]; Dest* FUN_004373D0(const Source* src); };
__forceinline void copyText(char* dst, const char* src) { if (!src) *dst = 0; else strncpy(dst, src, 32); }
// Initializes fields and copies dates and strings from the source.
// FUNCTION: 0x004373D0
Dest* Dest::FUN_004373D0(const Source* src) {
 Dest* self = this;
 self->a=0; self->b=0; self->c=0;
 self->first.FeslDateTime::FeslDateTime(); self->second.FeslDateTime::FeslDateTime();
 self->a=src->a; self->b=src->b; self->c=src->c; self->d=src->d;
 copyText(self->name, src->name);
 self->first=src->first;
 copyText(self->other, src->other);
 self->value=src->value; self->second=src->second; return self;
}


