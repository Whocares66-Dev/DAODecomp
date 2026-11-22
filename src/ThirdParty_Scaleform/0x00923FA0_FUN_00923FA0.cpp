// FLAGS: /O2 /Ob1 /Oy /GS- /EHsc /Gy /GF /MT /GR
#include <string.h>
#include <new>
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
void* __stdcall FUN_00419220(unsigned);
struct GASObject;
struct VTable { void* unk0; void (__fastcall *Release)(GASObject*, int) throw(); };
struct Arg;
struct Object { bool FUN_00920270(Arg*, const char*, int); };
struct GASObject { int unk0; unsigned unk4; VTable* unk8; int unkC; Object object; int pad[7]; GASObject(GASEnvironment*) throw(); };
struct RefObj { int pad[3]; int refs; void FUN_009802B0(); };
struct GASValue { void FUN_00984200(GASObject*); };
struct Pool { unsigned* data; };
RefObj* __fastcall FUN_00980310(unsigned**, void*, const char*, int, unsigned);
struct SubContext { int pad[0x23c/4]; Pool pool; };
struct Arg { SubContext* context; };
struct Context { int pad; GASValue* value; int pad2[4]; GASEnvironment* env; };
struct Format { unsigned background, text, underline; unsigned char flags; };
// Builds a value object describing the format's underline and color properties.
// FUNCTION: 0x00923FA0
void FUN_00923FA0(Context* context, Format* format) {
 GASObject* raw = (GASObject*)FUN_00419220(0x30);
 GASObject* obj;
 if (raw) {
  raw->unk4 = 0x56471e89;
  raw->unk8 = (VTable*)0x9fe1234a;
  obj = new (raw) GASObject(context->env);
 } else obj = 0;
 { __declspec(align(4)) Value style, underline, background, text;
 if (format->flags & 7) {
  const char* s;
  switch (format->flags & 7) {
   case 1: s="single"; break;
   case 2: s="thick"; break;
   case 3: s="dotted"; break;
   case 4: s="ditheredSingle"; break;
   case 5: s="ditheredThick"; break;
   default: s=0; break;
  }
  if (s) {
   SubContext* sub = ((Arg*)((char*)context->env + 0x78))->context;
   RefObj* ref = ((RefObj* (__thiscall *)(unsigned**, const char*, int, unsigned))FUN_00980310)(&sub->pool.data, s, strlen(s), 0);
   ++ref->refs;
   style.type=5; *(RefObj**)(style.pad + 3)=ref;
   ++ref->refs;
   obj->object.FUN_00920270(((Arg*)((char*)context->env + 0x78)), "underlineStyle", (int)&style);
   if (style.type >= 5) style.FUN_00983360();
   if (--ref->refs == 0) ref->FUN_009802B0();
  }
 }
 if (format->flags & 0x20) {
  underline.type=3; *(double*)(underline.pad + 3)=(double)(format->underline & 0xffffff);
  obj->object.FUN_00920270(((Arg*)((char*)context->env + 0x78)), "underlineColor", (int)&underline);
  if (underline.type >= 5) underline.FUN_00983360();
 }
 if (format->flags & 8) {
  background.type=3; *(double*)(background.pad + 3)=(double)(format->background & 0xffffff);
  obj->object.FUN_00920270(((Arg*)((char*)context->env + 0x78)), "backgroundColor", (int)&background);
  if (background.type >= 5) background.FUN_00983360();
 }
 if (format->flags & 0x10) {
  text.type=3; *(double*)(text.pad + 3)=(double)(format->text & 0xffffff);
  obj->object.FUN_00920270(((Arg*)((char*)context->env + 0x78)), "textColor", (int)&text);
  if (text.type >= 5) text.FUN_00983360();
 }
 }
 context->value->FUN_00984200(obj);
 if (obj) obj->unk8->Release(obj, 0);
}

