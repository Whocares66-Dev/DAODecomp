#include "GRefCountBaseImpl.h"
int** __fastcall FUN_0090F280(int**) throw();
struct GString { int* p; __forceinline GString() throw() { FUN_0090F280(&p); } };
class GFxTextFormat : public GRefCountBaseImpl {
public:
 GString a,b; int c,d; unsigned e; unsigned short f,g; unsigned char h,pad; unsigned short i;
 GFxTextFormat() throw();
 __forceinline GFxTextFormat(int) throw() { c=0; d=0; e=0xff000000; f=0; g=0; h=0; i=0; SetRefCountMode(1); }
 ~GFxTextFormat() throw();
 GFxTextFormat& FUN_00925AC0(const GFxTextFormat&) throw();
 GFxTextFormat FUN_009A0EE0(const GFxTextFormat&) throw();
 void FUN_009A13C0() throw();
};
class GFxTextParagraphFormat : public GRefCountBaseImpl {
public:
 int a; short b,c,d,e,f; int g,h; char i; short j;
 __forceinline GFxTextParagraphFormat() throw() { a=0;b=0;c=0;d=0;e=0;f=0;g=0;h=0;i=0;j=0; }
 __forceinline ~GFxTextParagraphFormat() throw() { FUN_009A0320(); }
 void FUN_009A0320() throw(); void FUN_009A0650() throw();
 GFxTextParagraphFormat& FUN_009A0710(const GFxTextParagraphFormat&) throw();
 GFxTextParagraphFormat FUN_009A08C0(const GFxTextParagraphFormat&) throw();
};
struct FormatOwner { char pad[0x20]; GFxTextParagraphFormat* para; GFxTextFormat* text; void FUN_0098C0B0(GFxTextParagraphFormat*) throw(); void FUN_0098BFC0(GFxTextFormat*) throw(); };
struct Context { char pad[0x10]; FormatOwner* owner; };
struct Flags { char pad[0x50]; unsigned short bits; };
class GFxTextEditor { public: char pad[0x98]; Flags* flags; Context* context; void FUN_009256D0(GFxTextFormat*, GFxTextParagraphFormat*) throw(); };
void __fastcall FUN_0098BFC0(void*, void*, GFxTextFormat*) throw();
// Applies text and paragraph formats to the current owner.
// FUNCTION: 0x009267E0
void __fastcall FUN_009267E0(GFxTextEditor* self, void*) throw() {
 GFxTextFormat text(0);
 GFxTextParagraphFormat para;
 GFxTextFormat* t = self->context->owner->text;
 GFxTextParagraphFormat* p = self->context->owner->para;
 if (!((unsigned char)(self->flags->bits >> 11) & 1)) {
  self->FUN_009256D0(&text,&para);
  if (t) text.FUN_00925AC0(t->FUN_009A0EE0(text));
  if (p) para.FUN_009A0710(p->FUN_009A08C0(para));
 } else {
  if (t) text.FUN_00925AC0(*t);
  if (p) para.FUN_009A0710(*p);
  GFxTextFormat t2;
  GFxTextParagraphFormat p2;
  t2.FUN_009A13C0(); p2.FUN_009A0650();
  text.FUN_00925AC0(t2.FUN_009A0EE0(text));
  para.FUN_009A0710(p2.FUN_009A08C0(para));
 }
 self->context->owner->FUN_0098BFC0(&text);
 self->context->owner->FUN_0098C0B0(&para);
}



