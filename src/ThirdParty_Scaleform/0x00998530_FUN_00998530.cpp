#include <new>
#include "GRefCountBaseImpl.h"
namespace DocumentTextLayout {
#include "GFxTextDocView/DocumentText.h"
}
#define GRefCountBaseImpl FilterRefCountBaseImpl
#define GRefCountBase FilterRefCountBase
#include "GFxTextFilter.h"
#undef GRefCountBase
#undef GRefCountBaseImpl
#define GRefCountBaseImpl StyledRefCountBaseImpl
#include "GFxStyledText.h"
#undef GRefCountBaseImpl
class GFxTextDocView;
class __declspec(novtable) ViewRefCountBaseImpl;
template<class T> class ViewRefCountBase;
template<> class __declspec(novtable) ViewRefCountBase<GFxTextDocView> : public GRefCountBaseImpl {};
#define GRefCountBaseImpl ViewRefCountBaseImpl
#define GRefCountBase ViewRefCountBase
typedef Ref StyledRef;
#define unk14E unk14E; GFxTextDocView(StyledRef*, StyledRef*, StyledRef*) throw()
#undef Ref
#define Ref ViewRef

#include "GFxTextDocView.h"
#undef unk14E
#undef Ref
#undef GRefCountBase
#undef GRefCountBaseImpl
namespace GMemory { void* __stdcall Alloc(unsigned); }
void* __fastcall FUN_009B28A0(char*, void*);
void __fastcall FUN_00991400(char*, void*, float);
void __fastcall FUN_00990CD0(void*);
// Constructs a document view and its owned styled text.
// FUNCTION: 0x00998530
GFxTextDocView::GFxTextDocView(Ref* a, Ref* b, Ref* c) throw() {
 p10.p=0;
 if (b) b->unk8->AddRef(b);
 p14.p=(ViewRef*)b; p18.p=0; _ReadWriteBarrier(); p1c=0;
 ((void* (__thiscall *)(Obj*))FUN_009B28A0)(&unk2C);
 *(short*)&unk2C.pad[0xe4]=0; _ReadWriteBarrier(); p11c.p=0;
 ((GFxTextFilter*)&ref120)->GFxTextFilter::GFxTextFilter();
 if (c) c->unk8->AddRef(c);
 p144.p=(ViewRef*)c;
 void* mem=GMemory::Alloc(0x30);
 typedef DocumentTextLayout::GFxTextDocView::DocumentText DocumentText;
 DocumentText* p;
 if (mem) {
  ((int*)mem)[1]=0x56471e89;
  ((unsigned*)mem)[2]=0x9fe1234a;
  new(mem) GFxStyledText(a);
  p=new(mem) DocumentText;
  p->target=(DocumentTextLayout::CommandTarget*)this;
 } else p=0;
 if (p10.p) ((Ref*)p10.p)->unk8->Release(p10.p,0);
 *(DocumentText* volatile*)&p10.p=p;
 struct TextFlags { volatile unsigned char mode : 6; };
 ((TextFlags*)&pad148[4])->mode=0;
 *(volatile short*)pad148=1;
 *(volatile int*)&pad24[4]=-1;
 *(volatile int*)pad24=-1;
 unk14E=0; pad148[5]=0;
 *(volatile float*)&unk2C.pad[0xc4]=0.0f;
 *(volatile float*)&unk2C.pad[0xc8]=0.0f;
 *(float*)&b=0.0f; *(float*)&b+=*(float*)&b;
 *(float*)&unk2C.pad[0xcc]=*(float*)&b;
 *(float*)&unk2C.pad[0xd0]=*(float*)&b;
 *(Item* volatile*)&p20=0;
 ((void (__thiscall *)(GFxTextDocView*,float))FUN_00991400)(this,1.0f);
 pad148[5] |= 0x80;
 *(int*)&unk2C.pad[0xdc]=0;
 FUN_00990CD0(this);
 *(int*)&unk2C.pad[0xd8]=0; *(int*)&unk2C.pad[0xd4]=0;
}
