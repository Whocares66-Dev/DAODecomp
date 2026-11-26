#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "GFxStream.h"  // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"
#include <string.h>
#include "GRenderer.h"  // verified class header (tools/adopt.py)
#include "gfx/GMatrix2D.h"
#include <stddef.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct Context { char pad[0x78]; struct Settings* settings; unsigned char version; };
struct Settings { char pad[0x294]; char flag; };
struct Node { virtual void f0(); virtual void f1(); virtual int f2(); };
struct ValueObject { char pad[0x10]; Node node; void FUN_009A6860(Context*, double*); };
struct Clip { char pad[0x6c]; Node node; };
struct Value { char FUN_00982F20(Context*); Clip* FUN_00982CA0(Context*); ValueObject* FUN_00983120(Context*); };
float FUN_00920110(float);
struct GFxASCharacter {
 virtual void slot1();
 virtual void slot2();
 virtual void slot3();
 virtual void slot4();
 virtual void slot5();
 virtual void slot6();
 virtual void slot7();
 virtual void slot8();
 virtual void slot9();
 virtual void slot10();
 virtual void slot11();
 virtual void slot12();
 virtual void slot13();
 virtual void slot14();
 virtual void slot15();
 virtual void slot16();
 virtual void slot17();
 virtual void slot18();
 virtual void slot19();
 virtual void slot20();
 virtual void slot21();
 virtual void slot22();
 virtual void slot23();
 virtual Context* vfunction23();
 bool vfunction61(int, Value*, int);
};
struct GFxSprite : GFxASCharacter {
 char pad[0x1c5]; unsigned char unk1C9, unk1CA;
 void FUN_00964E00(char); void FUN_0092A680(char); void FUN_0096BB70(Clip*); void FUN_00965500(float*);
 bool FUN_0096C290(int, Value*, int);
};
// Sets sprite properties from a value.

class GFxSpriteDef { public: GFxResource resource; int unkC; int unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C; unsigned char unk30; static int vftable; GFxSpriteDef(int parameter); };

namespace Renderer {
class ScaleformRenderer {
public:
    int pad0[0x48 / 4];
    float values[6];
    void FUN_0096EB80(const float* source);
};
}

struct Data { int words[8]; };
struct Object {
    void (__thiscall **vtable)(Object*);
    int unk04[9];
    Data unk28;
};
// Copies eight words and invokes the second virtual function.

struct FUN_0096EBD0_Target {
    int pad[0x23];
    unsigned short flags;
    void FUN_0096EBD0(char value);
};

// Sets or clears flag bit 13 at offset 0x8c.

struct FUN_0096EC80_Input {
    char pad0[0x30];
    char stream[0x2b4 - 0x30];
    char pad2b4[0x310 - 0x2b4];
    GFxStream* other;

    __forceinline GFxStream* GetStream() {
        return other ? other : (GFxStream*)stream;
    }
};

void FUN_009D6AF0(GFxStream*, int);

class FUN_0096EC80_Object {
public:
    GRenderer::Matrix matrix;
    GRenderer::Cxform cxform;
    unsigned unk38;
    unsigned short unk3C;
    char pad3E[2];
    unsigned unk40;
    unsigned char unk44;

    bool FUN_0096EC80(FUN_0096EC80_Input*, int);
};

// Reads SWF button record flags, character ID, layer, matrix, optional cxform (tag 0x22), filter list, and blend mode from a stream.

struct Element { GMatrix2D matrix; GRenderer::Cxform color; unsigned n; char pad[8]; char unk44; char pad45[3]; };
class FUN_0096EE80_Context { public: Element* data; unsigned size; unsigned capacity; void FUN_0096EE80(unsigned); void FUN_0096F3B0(unsigned);
 __forceinline void Reserve(unsigned n, unsigned value, unsigned cap) {
 unsigned flags=value>>30;
 if(flags) { if((unsigned char)(flags>>1)&1) { if(n < cap) return; } if((flags&1) && !n) return; }
 *(volatile unsigned*)&capacity=(value&0xc0000000)|n;
 if(!n) { Element* p = *(Element* volatile*)&data; if(p) GMemory::Free(p); data=0; }
 else if(data) data=(Element*)GMemory::Realloc(data,n*72);
 else { unsigned bytes=n*72; data=(Element*)GMemory::Alloc(bytes); memset(data,0,bytes); }
 } };
// Resizes the array and initializes newly added elements.

void FUN_00910540(GFxStream*, const char*, ...);
struct EnvelopeEntry { unsigned value; unsigned short a, b; };
struct EnvelopeArray { EnvelopeEntry* entries; unsigned size, capacity; void FUN_0096F340(unsigned); };
struct SoundInfo {
    bool flag0, flag1, hasEnvelope, hasLoops, hasOutPoint, hasInPoint;
    unsigned inPoint, outPoint;
    unsigned short loopCount;
    EnvelopeEntry* entries;
    unsigned size, capacity;
};
// Reads sound flags and optional points, loops and envelope from a stream.

int** __fastcall FUN_0090F280(int**);
class GASActionBufferData : public GRefCountBaseImpl { public: volatile int a; int b,c; int* d; __forceinline GASActionBufferData() throw() : a(0),b(0),c(0) { FUN_0090F280(&d); SetRefCountMode(1); } void FUN_00936A50(void*); };
class GStream { public: char pad[0x15]; char flag; char pad2[0x12]; int pos,end; char pad3[4]; unsigned char* data; void FUN_00915C40(int); };
void FUN_00933CB0(GStream*, const char*, ...);
template<class T> class GArrayDataBase { public: T* data; unsigned size,capacity; void Resize(unsigned); };
class GFxButton { public: unsigned value; GArrayDataBase<GASActionBufferData*> actions; void FUN_0096F860(GStream*,int); };
// Reads button actions and appends an action buffer.

struct ScaleformObject {
    int pad00[7];
    int field1C;
    int field20;
    int field24;
    int pad28[7];
    int field44;
    int field48;
    int field4C;
    int pad50[7];
    int field6C;
    int field70;
    int field74;
    int pad78[7];
    int field94;
    int field98;
    int field9C;

    ScaleformObject* FUN_0096FA80();
};

// Clears the object's pointer and state fields.

// From src/ThirdParty_Scaleform/0x0096C290_FUN_0096C290.cpp
// FUNCTION: 0x0096C290
bool GFxSprite::FUN_0096C290(int id, Value* value, int flags) {
 if (GFxASCharacter::vfunction61(id,value,flags)) return true;
 switch(id) {
 case 4: case 5: case 12: return true;
 case 0x1c: FUN_00964E00(value->FUN_00982F20(vfunction23())); return true;
 case 0x21: unk1C9 = value->FUN_00982F20(vfunction23()) ? 1 : 2; return true;
 case 0x22: unk1CA = value->FUN_00982F20(vfunction23()) ? 1 : 2; return true;
 case 0x45: if(vfunction23()->settings->flag == 1) { FUN_0092A680(value->FUN_00982F20(vfunction23())); return true; } break;
 case 0x25: { Clip* p=value->FUN_00982CA0(vfunction23()); if(p && p->node.f2()==2) { FUN_0096BB70(p); return true; } FUN_0096BB70(0); return false; }
 case 0x24: if(vfunction23()->version >= 8) { Context* c=vfunction23(); ValueObject* p=value->FUN_00983120(c); if(p && p->node.f2()==0x11) { double d[4]; p->FUN_009A6860(c,d); float f[4]; f[0]=FUN_00920110((float)d[0]); f[1]=FUN_00920110((float)d[1]); f[2]=FUN_00920110((float)(d[2]-d[0])); f[3]=FUN_00920110((float)(d[3]-d[1])); FUN_00965500(f); } else FUN_00965500(0); return true; } break;
 }
 return false;
}

// From src/ThirdParty_Scaleform/0x0096C670_FUN_0096C670.cpp
// FUNCTION: 0x0096C670
GFxSpriteDef::GFxSpriteDef(int parameter) : resource() {
    unkC = 0x40000;
    *(volatile int*)this = (int)&GFxSpriteDef::vftable;
    unk10 = parameter; unk14 = 0; unk18 = 0; unk1C = 0;
    unk20 = 0; unk24 = 0; unk28 = 0; unk2C = 0; unk30 = 0;
}

// From src/ThirdParty_Scaleform/0x0096EB80_FUN_0096EB80.cpp
// FUNCTION: 0x0096EB80
void Renderer::ScaleformRenderer::FUN_0096EB80(const float* source)
{
    values[0] = source[0];
    values[1] = source[1];
    values[2] = source[2];
    values[3] = source[3];
    values[4] = source[4];
    values[5] = source[5];
}

// From src/ThirdParty_Scaleform/0x0096EBB0_FUN_0096EBB0.cpp
// FUNCTION: 0x0096EBB0
void __fastcall FUN_0096EBB0(Object* object, void*, const Data& data) {
    void (__thiscall **vtable)(Object*) = object->vtable;
    object->unk28 = data;
    vtable[1](object);
}

// From src/ThirdParty_Scaleform/0x0096EBD0_FUN_0096EBD0.cpp
// FUNCTION: 0x0096EBD0
void FUN_0096EBD0_Target::FUN_0096EBD0(char value)
{
    if (value)
        flags |= 0x2000;
    else
        flags &= 0xdfff;
}

// From src/ThirdParty_Scaleform/0x0096EC80_FUN_0096EC80.cpp
// FUNCTION: 0x0096EC80
bool FUN_0096EC80_Object::FUN_0096EC80(FUN_0096EC80_Input* input, int type) {
    unsigned flags = input->GetStream()->ReadU8();
    if (!flags)
        return false;

    GFxStream* stream = input->GetStream();
    unk44 = 0;
    if (flags & 8)
        unk44 = 1;
    if (flags & 4)
        unk44 |= 2;
    if (flags & 2)
        unk44 |= 4;
    if (flags & 1)
        unk44 |= 8;

    unk38 = input->GetStream()->ReadU16();
    unk3C = input->GetStream()->ReadU16();
    stream->ReadMatrix(&matrix);
    if (type == 0x22)
        stream->ReadCxformRgba(&cxform);
    if (flags & 0x10)
        FUN_009D6AF0(stream, 0);
    if (flags & 0x20) {
        unsigned char value = stream->ReadU8();
        if (value < 1 || value > 14)
            value = 1;
        unk40 = value;
    } else {
        unk40 = 0;
    }
    return true;
}

// From src/ThirdParty_Scaleform/0x0096F3B0_FUN_0096F3B0.cpp
// FUNCTION: 0x0096F3B0
void FUN_0096EE80_Context::FUN_0096F3B0(unsigned n) {
 unsigned newSize = *(volatile unsigned*)&n; unsigned oldCapacity = capacity; unsigned oldSize = size; unsigned cap = oldCapacity & 0x3fffffff;
 size = newSize;
 if (!n) {
  Reserve(0, oldCapacity, cap);
 } else if (newSize > (oldCapacity & 0x3fffffff) || newSize <= (cap >> 1)) FUN_0096EE80((newSize >> 2) + newSize);
 if (oldSize < newSize) {
  unsigned offset = oldSize * 72; unsigned count = newSize - oldSize;
  do {
   Element* e = (Element*)((char*)data + offset);
   if (e) { e->matrix.SetIdentity(); e->color.GRenderer::Cxform::Cxform(); e->n = 0x40000; e->unk44 = 0; }
   offset += 72;
  } while (--count);
 }
}

// From src/ThirdParty_Scaleform/0x0096F470_FUN_0096F470.cpp
// FUNCTION: 0x0096F470
void __fastcall FUN_0096F470(SoundInfo* self, void*, GFxStream* stream) {
    self->loopCount = 0;
    self->outPoint = 0;
    self->inPoint = 0;
    stream->ReadUInt(2);
    self->flag1 = stream->ReadUInt(1) != 0;
    self->flag0 = stream->ReadUInt(1) != 0;
    self->hasEnvelope = stream->ReadUInt(1) != 0;
    self->hasLoops = stream->ReadUInt(1) != 0;
    self->hasOutPoint = stream->ReadUInt(1) != 0;
    self->hasInPoint = stream->ReadUInt(1) != 0;
    if (self->hasInPoint) self->inPoint = stream->ReadU32();
    if (self->hasOutPoint) self->outPoint = stream->ReadU32();
    if (self->hasLoops) self->loopCount = stream->ReadU16();
    if (self->hasEnvelope) {
        unsigned count = stream->ReadU8();
        ((EnvelopeArray*)&self->entries)->FUN_0096F340(count);
        for (int i = 0; i < (int)count; ++i) {
            self->entries[i].value = stream->ReadU32();
            self->entries[i].a = stream->ReadU16();
            self->entries[i].b = stream->ReadU16();
        }
    } else {
        unsigned flags = self->capacity;
        unsigned capacity = flags & 0x3fffffff;
        self->size = 0;
        unsigned mode = flags >> 30;
        if (!mode || ((((unsigned char)(mode >> 1) & 1) == 0) || capacity <= 0) && !(mode & 1)) {
            self->capacity = flags & 0xc0000000;
            if (self->entries) GMemory::Free(self->entries);
            self->entries = 0;
        }
    }
    FUN_00910540(stream,"  HasEnvelope = %d\n", self->hasEnvelope);
    FUN_00910540(stream,"  HasLoops = %d\n", self->hasLoops);
    FUN_00910540(stream,"  HasOutPoint = %d\n", self->hasOutPoint);
    FUN_00910540(stream,"  HasInPoint = %d\n", self->hasInPoint);
    FUN_00910540(stream,"  InPoint = %d\n", self->inPoint);
    FUN_00910540(stream,"  OutPoint = %d\n", self->outPoint);
    FUN_00910540(stream,"  LoopCount = %d\n", self->loopCount);
    FUN_00910540(stream,"  envelope size = %d\n", self->size);
}

// From src/ThirdParty_Scaleform/0x0096F860_FUN_0096F860.cpp
// FUNCTION: 0x0096F860
void GFxButton::FUN_0096F860(GStream* stream, int type) {
 if(type == 7) value=8;
 else { stream->flag=0; if(stream->end-stream->pos<2) stream->FUN_00915C40(2); unsigned short v=(stream->data[stream->pos+1]<<8)|stream->data[stream->pos]; stream->pos+=2; value=v; }
 FUN_00933CB0(stream,"-- actions in button\n");
 GASActionBufferData* p=(GASActionBufferData*)GMemory::Alloc(0x20);
 if(p) { ((int*)p)[1]=0x56471e89; ((int*)p)[2]=0x9fe1234a; p=::new(p) GASActionBufferData; } else p=0;
 p->FUN_00936A50(stream);
 GArrayDataBase<GASActionBufferData*>* a=&actions; unsigned n=a->size+1; a->Resize(n); a->data[n-1]=p;
}

// From src/ThirdParty_Scaleform/0x0096FA80_FUN_0096FA80.cpp
// FUNCTION: 0x0096FA80
ScaleformObject* ScaleformObject::FUN_0096FA80() {
    int zero = 0;
    ScaleformObject* self = this;
    self->field1C = zero;
    self->field44 = zero;
    self->field20 = zero;
    self->field24 = zero;
    self->field48 = zero;
    self->field4C = zero;
    self->field6C = zero;
    self->field70 = zero;
    self->field74 = zero;
    self->field94 = zero;
    self->field98 = zero;
    self->field9C = zero;
    return self;
}
