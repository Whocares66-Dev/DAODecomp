#include "GRenderer.h"  // verified class header (tools/adopt.py)
#include "gfx/GMatrix2D.h"

class GFxShapeNoStyles {
public:
    void vfunction5(int a, float b, int c, int d);
    void FUN_0094A640(int, float, int, int, float);
};
extern float DAT_00AE752C;
// Forwards the four arguments with a fixed scale value.

struct AnonymousThis {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void* f16();
 char pad4[0x64]; unsigned short unk68;
 void FUN_0097B100(GRenderer::Cxform*); void FUN_0097B040(GMatrix2D*); int FUN_0097B140();
};
struct Context { int pad[7]; int flags; };
struct Color { int v[8]; };
struct Params { Context** context; int a,b; float matrix[6]; Color color; int c,d,e; };
struct GFxShapeBase {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(int*,int*,int*,int*);
 GRectF bounds; char pad14[0x18]; unsigned char flags;
 void Display(Params*, bool, AnonymousThis*);
 void FUN_0094C8F0(Context**, AnonymousThis*);
};
// Builds display parameters and draws the shape if it intersects the viewport.

class GFxConstShapeWithStyles {
public:
    int pad0[14];
    int unk38;
    int unk3C;
    int unk40;
    int vfunction11(int* out);
};

class GFxShapeWithStyles {
public:
    char pad_0000[0x74];
    float field_0x74;
    void SetField74(float v);
};

// Returns the 16-byte value at +0x78 by copy.
struct Value {
    float x;
    float y;
    float z;
    float w;
    Value() {}
    Value(const Value& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct Object {
    int pad[0x78 / 4];
    Value unk78;
    Value FUN_0094CE80();
};

struct Node { Node* next; };
struct State { char pad[0x30]; Node* unk30; Node* unk34; int unk38; Node* unk3C; int unk40; Node* unk44; Node* unk48; int unk4C; Node* unk50; };
// Splices two pending lists into the main list.

struct UnknownObject {
    int pad0[23];
    unsigned value;
    int pad60;
    unsigned counter;
    void FUN_0094D5E0(unsigned* out);
};

// Advances the object's counter and optionally returns its prior value.

struct Obj { int unk0, unk4, unk8, unkC; Obj(int value); };

class GFxMovieRoot {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vfunction21(void*);
    char pad04[0x34];
    int unk38;
    char pad3C[0x44];
    int unk80;
    void FUN_0094D640(int value);
};
// Stores a value and passes the field at offset 0x38 to a virtual method.

struct Stream { char pad0[0x15]; unsigned char unk15; char pad16[0x12]; int unk28, unk2C, unk30; unsigned char* unk34; void FUN_00915C40(int); };
struct Input { char pad0[0x30]; Stream unk30; char pad68[0x2a8]; Stream* unk310; };
struct Result { int unk0, unk4, unk8; };

__forceinline unsigned short ReadWord(Stream* s) {
    s->unk15 = 0;
    if (s->unk2C - s->unk28 < 2) s->FUN_00915C40(2);
    int pos = s->unk28;
    unsigned short v = (s->unk34[pos+1] << 8) | s->unk34[pos];
    s->unk28 = pos + 2;
    return v;
}
// Reads one or two little-endian words from the input stream.

struct Entry94DB90 { int a, b, c, d, e; };

struct Owner94DB90 {
    int pad0[0x7d0 / 4];
    int unk7D0;
    int unk7D4;
};

// Advances a 100-entry cursor and returns the selected 20-byte entry.

// From src/ThirdParty_Scaleform/0x0094C3F0_FUN_0094C3F0.cpp
// FUNCTION: 0x0094C3F0
void GFxShapeNoStyles::vfunction5(int a, float b, int c, int d) {
    FUN_0094A640(a, b, c, d, DAT_00AE752C);
}

// From src/ThirdParty_Scaleform/0x0094C8F0_FUN_0094C8F0.cpp
// FUNCTION: 0x0094C8F0
void GFxShapeBase::FUN_0094C8F0(Context** context, AnonymousThis* display) {
 GRenderer::Cxform color;
 display->FUN_0097B100(&color);
 GMatrix2D matrix;
 display->FUN_0097B040(&matrix);
 int c = display->FUN_0097B140();
 Params p;
 p.context = context; p.a=0; p.b=0; for (int i=0;i<6;i++) p.matrix[i]=matrix.M_[0][i]; p.color=*(Color*)&color; p.c=c; p.d=0; p.e=0;
 if (flags & 0x10) {
  GRectF& rect = *(GRectF*)&matrix;
  ((GMatrix2D*)p.matrix)->EncloseTransform(&rect, bounds);
  float* viewport = (float*)((char*)display->f16()+0x88);
  if (!(viewport[3] >= rect.Top && rect.Bottom >= viewport[1] && rect.Right >= viewport[0] && viewport[2] >= rect.Left) && !((*context)->flags & 0x100)) return;
 }
 if (flags & 0x40) f13(&p.a,&p.d,&p.b,&p.e);
 Display(&p, display->unk68 > 0, display);
}

// From src/ThirdParty_Scaleform/0x0094CAF0_FUN_0094CAF0.cpp
// FUNCTION: 0x0094CAF0
int GFxConstShapeWithStyles::vfunction11(int* out)
{
    *out = unk40;
    return unk38;
}

// From src/ThirdParty_Scaleform/0x0094CD90_FUN_0094CD90.cpp
// FUNCTION: 0x0094CD90
void GFxShapeWithStyles::SetField74(float v)
{
    field_0x74 = v;
}

// From src/ThirdParty_Scaleform/0x0094CE80_FUN_0094CE80.cpp
// FUNCTION: 0x0094CE80
Value Object::FUN_0094CE80()
{
    return unk78;
}

// From src/ThirdParty_Scaleform/0x0094D540_FUN_0094D540.cpp
// FUNCTION: 0x0094D540
void __fastcall FUN_0094D540(State* s) {
 if (s->unk3C || s->unk48) {
  if (s->unk3C) {
   if (!s->unk34) { s->unk44->next = s->unk30; s->unk30 = s->unk3C; }
   else { s->unk44->next = s->unk34->next; s->unk34->next = s->unk3C; }
   s->unk34 = s->unk44; s->unk40 = 0; s->unk44 = 0; s->unk3C = 0;
  }
  if (s->unk48) {
   if (!s->unk34) { s->unk50->next = s->unk30; s->unk30 = s->unk48; }
   else { s->unk50->next = s->unk34->next; s->unk34->next = s->unk48; }
   s->unk34 = s->unk50; s->unk4C = 0; s->unk50 = 0; s->unk48 = 0;
  }
 }
}

// From src/ThirdParty_Scaleform/0x0094D5E0_FUN_0094D5E0.cpp
// FUNCTION: 0x0094D5E0
void UnknownObject::FUN_0094D5E0(unsigned* out)
{
    if (out != 0)
        *out = value;
    ++counter;
    value = counter;
}

// From src/ThirdParty_Scaleform/0x0094D600_FUN_0094D600.cpp
// FUNCTION: 0x0094D600
Obj::Obj(int value)
{
    unk4 = value;
    unk0 = 0;
    unkC = 0;
    unk8 = 0;
}

// From src/ThirdParty_Scaleform/0x0094D640_FUN_0094D640.cpp
// FUNCTION: 0x0094D640
void GFxMovieRoot::FUN_0094D640(int value) {
    unk80 = value;
    vfunction21(&unk38);
}

// From src/ThirdParty_Scaleform/0x0094DAD0_FUN_0094DAD0.cpp
// FUNCTION: 0x0094DAD0
void __fastcall FUN_0094DAD0(Result* self, void*, Input* input, int type) {
    if (type == 5) {
        Stream* s = input->unk310;
        if (!s) s = &input->unk30;
        self->unk8 = ReadWord(s);
    }
    Stream* s = input->unk310;
    if (!s) s = &input->unk30;
    self->unk4 = ReadWord(s);
}

// From src/ThirdParty_Scaleform/0x0094DB90_FUN_0094DB90.cpp
// FUNCTION: 0x0094DB90
Entry94DB90* __fastcall FUN_0094DB90(Owner94DB90* self) {
    if (self->unk7D4 == 100) {
        ++self->unk7D0;
        self->unk7D4 = 99;
        if (self->unk7D0 == 100)
            self->unk7D0 = 0;
    }
    unsigned index = self->unk7D0 + self->unk7D4;
    if (index >= 100)
        index -= 100;
    ++self->unk7D4;
    return (Entry94DB90*)((char*)self + index * 20);
}
