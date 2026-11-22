#include "GRefCountBaseImpl.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
int** __fastcall FUN_0090F280(int**);
struct GString { int* p; GString() throw() { FUN_0090F280(&p); } };
class GFxTextFormat : public GRefCountBaseImpl { public:
 GString unk10, unk14; volatile int unk18, unk1C; unsigned unk20; short unk24, unk26; char unk28; short unk2A;
 __forceinline GFxTextFormat() throw() { unk18=0; unk1C=0; _ReadWriteBarrier(); unk20=0xff000000; unk24=0; unk26=0; unk28=0; unk2A=0; SetRefCountMode(1); }
 virtual ~GFxTextFormat() throw();
};
class GFxTextParagraphFormat : public GRefCountBaseImpl { public:
 int unk10; short unk14, unk16, unk18, unk1A, unk1C; int unk20, unk24; char unk28; short unk2A;
 __forceinline GFxTextParagraphFormat() throw() : unk10(0), unk14(0), unk16(0), unk18(0), unk1A(0), unk1C(0), unk20(0), unk24(0), unk28(0), unk2A(0) {}
 virtual ~GFxTextParagraphFormat() throw();
};
struct GASObject; struct GASEnvironment;
struct RefOps { void* a; void (__fastcall *release)(GASObject*, int); };
struct GASObjectInterface { virtual ~GASObjectInterface() throw(); int unk4; char pad8[0x18]; void FUN_00920440(GASEnvironment*, GASObject*); void FUN_009202F0(GASEnvironment*, const char*, void*, void*); };
struct GASObject : GRefCountBaseImpl, GASObjectInterface { GASObject(int) throw(); };
struct GASValue { unsigned char type; int data[3]; void FUN_00983360(); };
struct Context { char pad[0x294]; char unk294; };
struct GASEnvironment { Context* context; };
struct EnvOwner { char pad[0x78]; GASEnvironment env; unsigned char version; };
struct Ptr { GASObject* p; };
Ptr* __fastcall FUN_00939640(void*, void*, Ptr*, unsigned);
class GASTextFormatObject : public GASObject { public:
 GFxTextFormat format; GFxTextParagraphFormat paragraph;
 GASTextFormatObject(EnvOwner*) throw();
 virtual ~GASTextFormatObject() throw();
};
// Constructs a text format object and registers its properties.
// FUNCTION: 0x009A2CC0
GASTextFormatObject::GASTextFormatObject(EnvOwner* owner) throw() : GASObject(0) {
 GASEnvironment* env = &owner->env;
 Ptr ptr; ((Ptr* (__thiscall *)(void*, Ptr*, unsigned))FUN_00939640)(env->context, &ptr, 0x20);
 FUN_00920440(env, ptr.p);
 if (ptr.p) ((RefOps*)ptr.p->unk8)->release(ptr.p, 0);
 GASValue value; unsigned char flags;
#define PROP(s) flags=2; value.type=1; FUN_009202F0(env,s,&value,&flags); if(value.type>=5) value.FUN_00983360();
 PROP("align") PROP("blockIndent") PROP("bold") PROP("bullet") PROP("color") PROP("font") PROP("indent") PROP("italic") PROP("leading") PROP("leftMargin") PROP("rightMargin") PROP("size") PROP("tabStops") PROP("target") PROP("underline") PROP("url")
 #undef PROP
 #define PROP(s) *(unsigned char*)&owner=2; value.type=1; FUN_009202F0(env,s,&value,(unsigned char*)&owner); if(value.type>=5) value.FUN_00983360();
 if(owner->version>=8) { PROP("kerning") PROP("letterSpacing") }
 if(env->context->unk294==1) { PROP("alpha") }
}



