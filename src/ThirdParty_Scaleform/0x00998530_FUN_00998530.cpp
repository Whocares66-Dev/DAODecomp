#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class GRefCountBaseImpl { public: GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl() throw(); int unk4, unk8, unkC; };
struct Ops { void (__thiscall *AddRef)(void*); void (__fastcall *Release)(void*, int); };
struct Ref { int unk0, unk4; Ops* unk8; };
class GFxStyledText : public GRefCountBaseImpl { public: char pad10[0x1c]; GFxStyledText(Ref*) throw(); };
class GFxTextFilter { public: char pad[0x24]; GFxTextFilter(); };
namespace GMemory { void* __stdcall Alloc(unsigned); }
void* __fastcall FUN_009B28A0(char*, void*);
void __fastcall FUN_00991400(char*, void*, float);
void __fastcall FUN_00990CD0(void*);
class GFxTextDocView : public GRefCountBaseImpl {
public:
 class DocumentText : public GFxStyledText { public: GFxTextDocView* unk2C; DocumentText(Ref* p, GFxTextDocView* owner) : GFxStyledText(p), unk2C(owner) {} virtual ~DocumentText(); };
 DocumentText* unk10; Ref* unk14; int unk18, unk1C, unk20, unk24, unk28;
 char unk2C[0xcc]; float unkF8, unkFC, unk100, unk104; int unk108, unk10C, unk110, unk114; short unk118; int unk11C; char unk120[0x24]; Ref* unk144; short unk148; short unk14A; volatile unsigned char unk14C : 6; unsigned char : 2; unsigned char unk14D, unk14E;
 GFxTextDocView(Ref*, Ref*, Ref*) throw();
};
// Constructs a document view and its owned styled text.
// FUNCTION: 0x00998530
GFxTextDocView::GFxTextDocView(Ref* a, Ref* b, Ref* c) throw() {
 unk10=0;
 if (b) b->unk8->AddRef(b);
 unk14=b; unk18=0; _ReadWriteBarrier(); unk1C=0;
 ((void* (__thiscall *)(char*))FUN_009B28A0)(unk2C);
 unk118=0; _ReadWriteBarrier(); unk11C=0;
 ((GFxTextFilter*)unk120)->GFxTextFilter::GFxTextFilter();
 if (c) c->unk8->AddRef(c);
 unk144=c;
 void* mem=GMemory::Alloc(0x30);
 DocumentText* p;
 if (mem) { ((int*)mem)[1]=0x56471e89; ((unsigned*)mem)[2]=0x9fe1234a; p=new(mem) DocumentText(a,this); } else p=0;
 if (unk10) ((Ref*)unk10)->unk8->Release(unk10,0);
 *(DocumentText* volatile*)&unk10=p; unk14C=0; *(volatile short*)&unk148=1; *(volatile int*)&unk28=-1; *(volatile int*)&unk24=-1; unk14E=0; unk14D=0;
 *(volatile float*)&unkF8=0.0; *(volatile float*)&unkFC=0.0; *(float*)&b = 0.0f; *(float*)&b += *(float*)&b; unk100=*(float*)&b; unk104=*(float*)&b; *(volatile int*)&unk20=0;
 ((void (__thiscall *)(char*,float))FUN_00991400)((char*)this,1.0f); unk14D |= 0x80; unk110=0; FUN_00990CD0(this); unk10C=0; unk108=0;
}




