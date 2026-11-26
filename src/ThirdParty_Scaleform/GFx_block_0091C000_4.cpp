#include "GFxStream.h"  // verified class header (tools/adopt.py)
#include <string.h>

class ArrayData { public: void FUN_004172D0(unsigned); char pad[12]; };
// These entry points are not yet declared by the shared stream header.
class Object;
class FUN_009173F0_owner { public: void FUN_009173F0(int); };
class FUN_0091C8D0_owner { public: char pad[0x24]; FUN_009173F0_owner* unk24; void FUN_0091C8D0(); };
class Object { public: char pad[0x30]; char stream[0x270-0x30]; unsigned unk270; char pad274[0x2e4-0x274]; unsigned unk2e4; char pad2e8[8]; unsigned unk2f0[6]; unsigned unk308; char pad30c[4]; GFxStream* unk310; void FUN_00918270(void**, int*); void FUN_0091E970(); };
extern void FUN_00910540(GFxStream*, const char*, ...);
extern void FUN_00918060(GFxStream*, const char*, ...);
typedef void (__stdcall *Loader)(Object*, int*);
extern Loader PTR_NoOp_8_00c16db0[];
extern Loader DAT_00c15f64[];
extern char DAT_00b49100[], DAT_00b49168[];
class Waiter { public: char pad[0x20]; void* unk20; unsigned unk24; char pad28[4]; float unk2c[4]; float unk3c; unsigned unk40; char pad44[0x30]; int unk74; volatile char unk78; char pad79[3]; int unk7c; char pad80[0x1c]; GWaitCondition condition; char padA0[0x44]; GLock lock; ArrayData arrf8, arr104; void FUN_00917260(int,int); bool FUN_00918D40(Object*,bool); void FUN_0091D370(Object*,FUN_0091C8D0_owner*); };
// Reads and dispatches tags from the stream until loading finishes or stops.

struct Entry { int unk0[3]; int refs; };
struct Store { Entry* FUN_00980310(const char*, int, unsigned); };
struct Owner { char unk0[0x22c]; Store store; };
// Interns a string and increments its reference count.

struct Pair { int unk0; int unk4; };
struct Range { int unk0; int unk4; int Check(Pair* param_1); };

class GFxCharacter {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void slot24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    int pad04[8];
    GFxCharacter* unk24;
    void FUN_0091FBC0();
};

// Delegates to the object at offset 0x24 through its virtual slot at 0x48.

class GFxASCharacter {
public:
    int pad0[31];
    int unk7C;
    void vfunction8(int value);
};
void FUN_0097B020();

struct Result {
    char pad0[0x9ca];
    bool unk9CA;
};
struct Interface {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C();
    virtual Result* f40();
};
// Sets a flag on the object returned by virtual slot 0x40, if present.

struct ScaleformObject {
    int pad0[0x31];
    unsigned short unkC4;
    void FUN_0091FE30(char enabled);
};

struct ScaleformFlagStorage {
    void FUN_0091FE50(char enabled);
};

struct FUN_0091FE70_Target {
    int pad[0x31];
    unsigned short flags;
    void FUN_0091FE70(char value);
};

// Sets or clears flag bit 7 at offset 0xC4.

struct Unnamed0091FE90 {
    int a0, a4, a8; unsigned char aC; char padD[3];
    int a10, a14, a18; unsigned char a1C; char pad1D[3];
    int a20, a24, a28; unsigned char a2C; char pad2D[3];
    int a30, a34, a38; unsigned char a3C; char pad3D[3];
    int a40, a44, a48; unsigned char a4C; char pad4D[3];
    unsigned char a50;
    Unnamed0091FE90* FUN_0091FE90(const Unnamed0091FE90& other);
};
// Copies five groups of fields and the final byte.

// From src/ThirdParty_Scaleform/0x0091D370_FUN_0091D370.cpp
// FUNCTION: 0x0091D370
void Waiter::FUN_0091D370(Object* obj, FUN_0091C8D0_owner* callback) {
 GFxStream* stream = obj->unk310;
 if (!stream) stream = (GFxStream*)obj->stream;
 lock.Lock(); arrf8.FUN_004172D0(unk40); arr104.FUN_004172D0(unk40); lock.Unlock();
 stream->LogParseClass(*(const GRectF*)unk2c);
 FUN_00910540(stream, "Note: SWF Frame Rate = %f, Frames = %d\n", (double)unk3c, unk40);
 unk7c=0; int total=0; bool notify=false; int limit=unk24/30; if(limit<0x2000) limit=0x2000;
 while((unsigned)stream->Tell() < obj->unk270) {
  if(unk78) { obj->FUN_0091E970(); if(callback) { if(callback->unk24) callback->unk24->FUN_009173F0(3); } else FUN_00917260(unk74,3); return; }
  GFxTagInfo info; int* values=(int*)&info; unsigned tag=stream->OpenTag(&info); total+=info.TagLength;
  if(notify && (unk74==1 || total>limit || info.TagLength>0x2000)) { condition.NotifyAll(); notify=false; total=0; }
  obj->FUN_00918270(&unk20, values);
  if(tag!=1) { Loader fn=0; if(tag<0x55) fn=PTR_NoOp_8_00c16db0[tag]; else if(tag-1000<=5) fn=DAT_00c15f64[tag]; if(fn) fn(obj,values); else { FUN_00910540(stream,"*** no tag loader for type %d\n",tag); stream->LogTagBytes(); } }
  stream->CloseTag(); ++unk7c;
  if(tag==1) { if(!FUN_00918D40(obj,false)) return; notify=true; FUN_00910540(stream,DAT_00b49168); if(callback) callback->FUN_0091C8D0(); }
  else if(tag==0 && (unsigned)stream->Tell() != obj->unk270) { FUN_00918060(stream,DAT_00b49100); break; }
 }
 if(obj->unk2f0[obj->unk2e4*3]>0) goto success; if(obj->unk2e4==0 && obj->unk308>0) goto success; FUN_00917260(unk74,2); return; success: FUN_00918D40(obj,true); if(callback) callback->FUN_0091C8D0();
}

// From src/ThirdParty_Scaleform/0x0091FA80_FUN_0091FA80.cpp
// FUNCTION: 0x0091FA80
Entry** __fastcall FUN_0091FA80(char** self, void*, Entry** out, const char* text) {
    Owner* owner = (Owner*)(*self + 0x10);
    int length = strlen(text);
    Entry* result = owner->store.FUN_00980310(text, length, 0);
    ++result->refs;
    *out = result;
    return out;
}

// From src/ThirdParty_Scaleform/0x0091FAE0_FUN_0091FAE0.cpp
// FUNCTION: 0x0091FAE0
int Range::Check(Pair* param_1) { return !(param_1->unk4 + param_1->unk0 - 1 < unk0 || unk4 + unk0 - 1 < param_1->unk0); }

// From src/ThirdParty_Scaleform/0x0091FBC0_FUN_0091FBC0.cpp
// FUNCTION: 0x0091FBC0
void GFxCharacter::FUN_0091FBC0() {
    unk24->unk48();
}

// From src/ThirdParty_Scaleform/0x0091FC90_FUN_0091FC90.cpp
// FUNCTION: 0x0091FC90
void GFxASCharacter::vfunction8(int value)
{
    unk7C = value;
    FUN_0097B020();
}

// From src/ThirdParty_Scaleform/0x0091FDE0_FUN_0091FDE0.cpp
// FUNCTION: 0x0091FDE0
int FUN_0091FDE0(double value)
{
    union DoubleBits { double value; unsigned __int64 u; } bits;
    bits.value = value;
    if ((bits.u & 0x7ff0000000000000ui64) == 0x7ff0000000000000ui64) return 1;
    return 0;
}

// From src/ThirdParty_Scaleform/0x0091FE10_FUN_0091FE10.cpp
// FUNCTION: 0x0091FE10
void __fastcall FUN_0091FE10(Interface* p) {
    Result* result = p->f40();
    if (result) result->unk9CA = true;
}

// From src/ThirdParty_Scaleform/0x0091FE30_FUN_0091FE30.cpp
// FUNCTION: 0x0091FE30
void ScaleformObject::FUN_0091FE30(char enabled) {
    if (enabled) {
        unkC4 |= 2;
        return;
    }
    unkC4 &= 0xfffd;
}

// From src/ThirdParty_Scaleform/0x0091FE50_FUN_0091FE50.cpp
// FUNCTION: 0x0091FE50
void ScaleformFlagStorage::FUN_0091FE50(char enabled)
{
    if (enabled)
        *(unsigned short*)((char*)this + 0xC4) |= 4;
    else
        *(unsigned short*)((char*)this + 0xC4) &= 0xFFFB;
}

// From src/ThirdParty_Scaleform/0x0091FE70_FUN_0091FE70.cpp
// FUNCTION: 0x0091FE70
void FUN_0091FE70_Target::FUN_0091FE70(char value)
{
    if (value)
        flags |= 0x80;
    else
        flags &= 0xff7f;
}

// From src/ThirdParty_Scaleform/0x0091FE90_FUN_0091FE90.cpp
// FUNCTION: 0x0091FE90
Unnamed0091FE90* Unnamed0091FE90::FUN_0091FE90(const Unnamed0091FE90& o) {
    a0=o.a0; a4=o.a4; a8=o.a8; aC=o.aC;
    a10=o.a10; a14=o.a14; a18=o.a18; a1C=o.a1C;
    a20=o.a20; a24=o.a24; a28=o.a28; a2C=o.a2C;
    a30=o.a30; a34=o.a34; a38=o.a38; a3C=o.a3C;
    a40=o.a40; a44=o.a44; a48=o.a48; a4C=o.a4C;
    a50=o.a50; return this;
}
