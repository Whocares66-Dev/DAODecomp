#include <new>
#include "GFxTextDocView/DocumentText.h"
namespace GMemory { void* __stdcall Alloc(unsigned); }

void __fastcall FUN_00991400(char*, void*, float);
void __fastcall FUN_00990CD0(void*);
__forceinline Obj::Obj() { FUN_009B28A0(); }

// Constructs a document view and its owned styled text.
// FUNCTION: 0x00998530
GFxTextDocView::GFxTextDocView(Ref* a, Ref* b, Ref* c) throw()
    : p14(reinterpret_cast<GRefCountBaseImpl*>(b)), p1c(0),
      unk118(0),
      p144(reinterpret_cast<GRefCountBaseImpl*>(c)) {
 void* mem=GMemory::Alloc(0x30);
 DocumentText* p;
 if (mem) {
  ((int*)mem)[1]=0x56471e89;
  ((unsigned*)mem)[2]=0x9fe1234a;
  p=new(mem) DocumentText(a);
  p->target=(CommandTarget*)this;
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
