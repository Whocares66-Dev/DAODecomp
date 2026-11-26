#include "GFxTextDocView.h"
#include "gfx/GRefCount.h"
#include <new>
#include "GFxTextDocView/DocumentText.h"

void __fastcall FUN_00991400(char*, void*, float);
void __fastcall FUN_00990CD0(void*);
__forceinline Obj::Obj() { FUN_009B28A0(); }

// Constructs a document view and its owned styled text.

struct EntryIterator {
    EntryArray* array;
    int index;
    __forceinline bool IsFinished() const { return !array || (unsigned)index >= array->size || index < 0; }
    __forceinline void Advance() { if ((unsigned)index < array->size) ++index; }
    __forceinline int* Get() const { return array->data[index]; }
};



struct State;

void __fastcall FUN_00991070(State*);

void __fastcall FUN_00993B80(char*);



// From src/ThirdParty_Scaleform/0x00990AC0_FUN_00990AC0.cpp

// FUNCTION: 0x00990AC0
void GFxTextDocView::vfunction2(unsigned flags)
{
    if ((flags & 0x100) != 0)
        unk14E |= 2;
    else
        unk14E |= 1;
}

// From src/ThirdParty_Scaleform/0x009910E0_FUN_009910E0.cpp
// FUNCTION: 0x009910E0
void GFxTextDocView::FUN_009910E0(int* arg) {
    EntryIterator it = { &unk2C, 0 };
    bool found = false;
    while (!it.IsFinished()) {
        int* entry = it.Get();
        int key = arg[8];
        bool flag = (unsigned)entry[0] >> 31;
        int value = flag ? entry[1] : entry[7];
        if (key == value) {
            found = true;
            if (flag) entry[2] |= 0xffffff;
            else entry[2] = -1;
        } else if (found) break;
        it.Advance();
    }
    unk14E |= 1;
}

// From src/ThirdParty_Scaleform/0x00994400_FUN_00994400.cpp
// FUNCTION: 0x00994400
GFxTextDocView::~GFxTextDocView() throw() {
 FUN_00991070((State*)this);
 Item* item = p20; if (item) { item->FUN_009244B0(0); if (item->data) GMemory::Free(item->data); GMemory::Free(item); }
 char* p = p1c; p20 = 0; if (p) { FUN_00993B80(p); GMemory::Free(p); }
}

// From src/ThirdParty_Scaleform/0x00998530_FUN_00998530.cpp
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
  p=::new(mem) DocumentText(a);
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
