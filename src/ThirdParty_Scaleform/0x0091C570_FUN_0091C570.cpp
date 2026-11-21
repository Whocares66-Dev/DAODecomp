#include "GRefCountBaseImpl.h"
#include "GFxResource.h"
#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
__forceinline int ZeroAfterBarrier() { _ReadWriteBarrier(); return 0; }
namespace GMemory { void* __stdcall Alloc(unsigned); }
unsigned* __fastcall FUN_009171E0(unsigned*) throw();
int** __fastcall FUN_0090F280(int**) throw();
struct Init10 { unsigned x[3]; Init10() { FUN_009171E0(x); } };
struct InitPtr { int* p; InitPtr() throw() { FUN_0090F280(&p); _ReadWriteBarrier(); } };
struct Key { unsigned value; Key(unsigned v) : value(v) {} Key(const Key& k) : value(k.value) {} };
struct Object { Object(const char* s) throw(); void FUN_0090F2A0(const char*) throw(); };
struct GMutex { char data[28]; GMutex(bool,bool) throw(); };
struct GWaitCondition { int data; GWaitCondition() throw(); };
struct GLock { char data[20]; GLock(unsigned) throw(); };
struct Target { char data[12]; Target(unsigned short) throw(); void* operator new(unsigned n) { return GMemory::Alloc(n); } };
struct GFxSpriteDef : GFxResource { char pad[0x28]; GFxSpriteDef(int) throw(); void FUN_0096B000(); void* operator new(unsigned n) { return GMemory::Alloc(n); } };
struct GFxEditTextCharacterDef : GFxResource { char pad[0x4c]; GFxEditTextCharacterDef() throw(); void FUN_009235F0(); void* operator new(unsigned n) { return GMemory::Alloc(n); } };
class GFxMovieDataDef { public: class LoadTaskDataBase; class LoadTaskData; };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxMovieDataDef::LoadTaskDataBase { public: unsigned unk10[3]; LoadTaskDataBase() { FUN_009171E0(unk10); } };
class GFxMovieDataDef::LoadTaskData : public GRefCountBaseImpl, public GFxMovieDataDef::LoadTaskDataBase {
public:
 Target* unk1C; Object unk20;
 struct State {
 int unk24,unk28; char pad2C[0x10]; float unk3C; int unk40,unk44,unk48,unk4C,unk50; volatile short unk54; short pad56; int unk58; InitPtr unk5C,unk60; int unk64,unk68,unk6C,unk70,unk74; char unk78; char pad79[3]; int unk7C;
 State() : unk24(0),unk28(-1),unk3C(1.0f),unk44(0) { unk48=0; unk50=0; unk4C=0; unk58=0; unk54=0; unk40=1; }
 } state;
 GMutex mutex; GWaitCondition wait; volatile int unkA0,unkA4,unkA8,unkAC,unkB0,unkB4,unkB8; int unkBC,unkC0; GLock lockC4; volatile int unkD8,unkDC; int unkE0; GLock lockE4; int unkF8,unkFC,unk100,unk104,unk108,unk10C,unk110,unk114; int unk118;
 LoadTaskData(int,const char*) throw();
 void FUN_0091BB70(Key, GFxResource*);
 __forceinline void Add(unsigned v,GFxResource* r) { Key k(v); FUN_0091BB70(k,r); }
};
// Initializes movie loading state and registers built-in resources.
// FUNCTION: 0x0091C570
GFxMovieDataDef::LoadTaskData::LoadTaskData(int parameter,const char* text) throw() : unk20(text), mutex(true,false), unkA0(0), unkA4(0), unkA8(0), unkAC(0), unkB0(0), unkB4(0), unkB8(0), unkBC(0), lockC4(0), unkD8(0), unkDC(0), unkE0(ZeroAfterBarrier()), lockE4(0), unkF8(0), unkFC(0), unk100(0), unk104(0), unk108(0), unk10C(0), unk114(0) {







 _ReadWriteBarrier(); unk118=0x50000; SetRefCountMode(1); state.unk64=0; state.unk68=0; state.unk6C=0;
 unk1C=new Target(0x1fe2); _ReadWriteBarrier();
 state.unk78=0; state.unk70=0; state.unk74=0; state.unk7C=0; unkC0=0; unk110=0;
 GFxSpriteDef* sprite=new GFxSpriteDef(parameter); sprite->FUN_0096B000(); Add(0x10001,sprite);
 GFxEditTextCharacterDef* edit=new GFxEditTextCharacterDef; edit->FUN_009235F0(); Add(0x10002,edit);
 if(edit) edit->Release(); if(sprite) sprite->Release();
}



