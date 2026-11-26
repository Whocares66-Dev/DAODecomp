#include "gfx/GRefCount.h"
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include <math.h>

float FUN_009445E0(float, float, float, float);

struct Entry { void* data; int unk4, unk8, unkC; GFxResource* resource; void FUN_00943320(int); };
struct Array { Entry** data; unsigned size, capacity; void FUN_00944220(); };
// Releases the entries and clears their array.

struct Stream { char pad0[0x15]; char unk15; char pad16[0x12]; int unk28, unk2C, unk30; unsigned char* unk34; void FUN_00915C40(int); };

struct ResourceId { unsigned value; ResourceId(unsigned v) : value(v) {} };
class ResourceTableOwner { public: void FUN_0091BB70(ResourceId, GFxResource*); };
struct Loader { char pad0[0x1c]; char unk1C[0xc]; ResourceTableOwner* unk28; int unk2C; Stream unk30; char pad68[0x27c]; int unk2E4; char pad2E8[0x28]; Stream* unk310; };
class GFxStaticTextCharacterDef : public GFxResource { public: char pad[0x48]; GFxStaticTextCharacterDef() throw(); void FUN_00943DB0(Loader*, int); void* operator new(unsigned) { return GMemory::Alloc(0x48); } };
void FUN_009105E0(char*, const char*, ...);
// Reads a text character definition and registers its resource.

// best attempt, score 4 (0 = match), Claude Haiku (subscription): NAME: 0x009779B0 ?SetIdentity@GMatrix2D@@QAEXXZ cannot be right because the address library gives the callee the raw mangled symbol as its name, and the checker wants the declaration spelled exactly that way, which C++ cannot declare as a member. Declared as GMatrix2D::SetIdentity (a member of GMatrix2D, no stack args, plain ret) the bytes match: 0 bytes differ, score 4, the only remaining problem is that name check. The function itself: thiscall member at 0x00944410 that calls the callee on this+4 and returns this (push esi; mov esi,ecx; lea ecx,[esi+4]; call; mov eax,esi; pop esi; ret). Its owning class is unknown (stand-in GFxStandIn with unk0 and GMatrix2D matrix at +4; the name FUN_00944410 is unproposed). Best candidate in best.cpp.

class GMatrix2D {
public:
    void SetIdentity();
};

class GFxStandIn {
public:
    int unk0;
    GMatrix2D matrix;   // at +4
    GFxStandIn* FUN_00944410();
};

struct Src {
    char pad0[0x10];
    float f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44, f48, f4c, f50, f54, f58, f5c, f60;
    // Writes 19 floats of the object (skipping +0x28 and +0x34) to a buffer.
    void FUN_00944440(float* out);
};

class GFxShapeBase {
public:
    int vfunction11(int* out);
};

struct ScaleformObject {
 int unk0;
 int unk4;
 int unk8;
 int unkC;
 int unk10;
 int unk14;
 int unk18;
 int unk1C;
 char unk20;
 int unk24;
 int unk28;
 int unk2C;
 int unk30;
 int unk34;
 int unk38;
 int unk3C;
 int unk40;
 int unk44;
 int unk48;
 int unk4C;
 int unk50;
 int unk54;
 int unk58;
 int unk5C;
 int unk60;
 int unk64;
 int unk68;
 float unk6C;
 char unk70;
 ScaleformObject& FUN_00944BD0(const ScaleformObject&);
};
// Copies the fields of an object, preserving its first word.

struct FUN_00945810_Data {
    int pad0[0x2c / 4];
    int width;
    int height;
    int pad34[0x6c / 4 - 0x34 / 4];
    float scale;
    unsigned char flags;
};

struct FUN_00945810_Object {
    FUN_00945810_Data* data;
    void GetSize(float* width, float* height);
};

struct Data {
 char pad0[0x20]; unsigned char type; char pad21[0xb];
 int x,y; char pad34[0x20]; int dx2,dy2,dx1,dy1,dx,dy; float scale; unsigned char flags;
 void FUN_00944C90();
};
struct Result { float x1,y1,x2,y2; bool flag; };
struct Reader { Data* data; int count; void FUN_00945840(Result*, bool); };
// Reads a line or curve segment and advances the stream.

// From src/ThirdParty_Scaleform/0x00944220_FUN_00944220.cpp
// FUNCTION: 0x00944220
void Array::FUN_00944220() {
 unsigned count = size;
 for (unsigned i = 0; i < count; ++i) {
  if (data[i]) {
   Entry* entry = data[i];
   if (entry) {
    if (!entry->unkC && entry->resource) entry->resource->Release();
    entry->FUN_00943320(0);
    if (entry->data) GMemory::Free(entry->data);
    GMemory::Free(entry);
   }
  }
 }
 unsigned cap = capacity;
 size = 0;
 unsigned flags = cap >> 30;
 if (flags == 0 || ((((unsigned short)(flags >> 1) & 1) == 0 || (cap & 0x3fffffff) <= 0) && ((flags & 1) == 0))) {
  capacity = cap & 0xc0000000;
  if (data) GMemory::Free(data);
  data = 0;
 }
}

// From src/ThirdParty_Scaleform/0x00944330_FUN_00944330.cpp
// FUNCTION: 0x00944330
void __stdcall FUN_00944330(Loader* loader, int* arg) {
 Stream* stream = loader->unk310;
 if (!stream) stream = &loader->unk30;
 stream->unk15 = 0;
 if (stream->unk2C - stream->unk28 < 2) stream->FUN_00915C40(2);
 int pos = stream->unk28;
 unsigned short id = (stream->unk34[pos+1] << 8) | stream->unk34[pos];
 stream->unk28 = pos + 2;
 GFxStaticTextCharacterDef* def = new GFxStaticTextCharacterDef;
 FUN_009105E0(loader->unk1C, "TextCharacter, id = %d\n", id);
 def->FUN_00943DB0(loader, *arg);
 if (!loader->unk2E4) loader->unk28->FUN_0091BB70(id, def);
 if (def) def->Release();
}

// From src/ThirdParty_Scaleform/0x00944410_FUN_00944410.cpp
// FUNCTION: 0x00944410
GFxStandIn* GFxStandIn::FUN_00944410()
{
    matrix.SetIdentity();
    return this;
}

// From src/ThirdParty_Scaleform/0x00944420_FUN_00944420.cpp
// FUNCTION: 0x00944420
int __fastcall FUN_00944420(const char* value) {
    if (*value != 'A' && *value != 'C') {
        return 0;
    }
    return 1;
}

// From src/ThirdParty_Scaleform/0x00944440_FUN_00944440.cpp
// FUNCTION: 0x00944440
void Src::FUN_00944440(float* out)
{
    float* p = out;
    *p++ = f10;
    *p++ = f14;
    *p++ = f18;
    *p++ = f1c;
    *p++ = f20;
    *p++ = f24;
    *p++ = f2c;
    *p++ = f30;
    *p++ = f38;
    *p++ = f3c;
    *p++ = f40;
    *p++ = f44;
    *p++ = f48;
    *p++ = f4c;
    *p++ = f50;
    *p++ = f54;
    *p++ = f58;
    *p++ = f5c;
    *p++ = f60;
}

// From src/ThirdParty_Scaleform/0x009444F0_FUN_009444F0.cpp
// FUNCTION: 0x009444F0
void FUN_009444F0(float x0, float y0, float x1, float y1, float x2, float y2, float t, float* x, float* y)
{
    float a = t * (x1 - x0) + x0;
    float b = y0 + t * (y1 - y0);
    float c = (x2 - x1) * t + x1;
    *x = a + t * (c - a);
    float d = (y2 - y1) * t + y1;
    *y = b + (d - b) * t;
}

// From src/ThirdParty_Scaleform/0x00944580_FUN_00944580.cpp
// FUNCTION: 0x00944580
int GFxShapeBase::vfunction11(int* out) {
    *out = 0;
    return 0;
}

// From src/ThirdParty_Scaleform/0x009445E0_FUN_009445E0.cpp
// FUNCTION: 0x009445E0
float FUN_009445E0(float param_1, float param_2, float param_3, float param_4)
{
    param_1 = param_4 * (param_2 - param_1) + param_1;
    param_2 = (param_3 - param_2) * param_4 + param_2;
    return param_1 + (param_2 - param_1) * param_4;
}

// From src/ThirdParty_Scaleform/0x00944630_FUN_00944630.cpp
// FUNCTION: 0x00944630
bool FUN_00944630(float x1,float y1,float x2,float y2,float x3,float y3,float x,float y) {
 if (!(y >= y1) || !(y < y3)) return false; {
 volatile float v = (y2-y1)*(x-x2)-(y-y2)*(x2-x1);
 int a = v > 0.0f;
 double dx = x-x3, dy = y-y3;
 v = (y3-y2)*dx-(x3-x2)*dy;
 int b = v > 0.0f;
 double d = y3-y1;
 v = d*dx-(x3-x1)*dy;
 int c = v > 0.0f;
 if (a & b & c) return true;
 if ((a ^ 1) & (b ^ 1) & (c ^ 1)) return false;
 v = (y1 - y2*2.0) + y3;
 float t = -1.0f;
 if ((float&)v == 0.0f) { (float&)v = (float)d; if ((float&)v != 0.0f) t = (y-y1)/(float&)v; }
 else t = ((float)sqrt((float)((y2*y2-(y3-y)*y1)-y*2.0*y2+y3*y))+y1-y2)/v;
 return FUN_009445E0(x1,x2,x3,t) < x;
 }
 return false;
}

// From src/ThirdParty_Scaleform/0x00944BD0_FUN_00944BD0.cpp
// FUNCTION: 0x00944BD0
ScaleformObject& ScaleformObject::FUN_00944BD0(const ScaleformObject& other) {
 unk4 = other.unk4;
 unk8 = other.unk8;
 unkC = other.unkC;
 unk10 = other.unk10;
 unk14 = other.unk14;
 unk18 = other.unk18;
 unk1C = other.unk1C;
 unk20 = other.unk20;
 unk24 = other.unk24;
 unk28 = other.unk28;
 unk2C = other.unk2C;
 unk30 = other.unk30;
 unk34 = other.unk34;
 unk38 = other.unk38;
 unk3C = other.unk3C;
 unk40 = other.unk40;
 unk44 = other.unk44;
 unk48 = other.unk48;
 unk4C = other.unk4C;
 unk50 = other.unk50;
 unk54 = other.unk54;
 unk58 = other.unk58;
 unk5C = other.unk5C;
 unk60 = other.unk60;
 unk64 = other.unk64;
 unk68 = other.unk68;
 unk6C = other.unk6C;
 unk70 = other.unk70;
 return *this;
}

// From src/ThirdParty_Scaleform/0x00945810_FUN_00945810.cpp
// FUNCTION: 0x00945810
void FUN_00945810_Object::GetSize(float* width, float* height) {
    *width = (float)data->width;
    *height = (float)data->height;
    if (data->flags & 0x80) {
        *width = *width * data->scale;
        *height = data->scale * *height;
    }
}

// From src/ThirdParty_Scaleform/0x00945840_FUN_00945840.cpp
// FUNCTION: 0x00945840
void Reader::FUN_00945840(Result* out, bool midpoint) {
 switch(data->type) {
 case 0x85:
  out->x1 = (float)(data->dx1 + data->x);
  out->y1 = (float)(data->dy1 + data->y);
  data->x += data->dx1 + data->dx2;
  data->y += data->dy1 + data->dy2;
  out->x2 = (float)data->x;
  out->y2 = (float)data->y;
  if (data->flags & 0x80) {
   out->x1 = data->scale * out->x1; out->y1 = data->scale * out->y1;
   out->x2 = data->scale * out->x2; out->y2 = data->scale * out->y2;
  }
  out->flag = true;
  ++count; data->FUN_00944C90(); return;
 case 0x84:
  out->x2 = (float)(data->dx + data->x);
  out->y2 = (float)(data->dy + data->y);
  if (midpoint) {
   out->x1 = (float)(data->x + data->dx * 0.5);
   out->y1 = (float)(data->dy * 0.5 + data->y);
   if (data->flags & 0x80) {
    out->x1 = data->scale * out->x1; out->y1 = data->scale * out->y1;
    out->x2 = data->scale * out->x2; out->y2 = data->scale * out->y2;
   }
   out->flag = true;
  } else {
   if (data->flags & 0x80) { out->x2 = data->scale * out->x2; out->y2 = data->scale * out->y2; }
   out->flag = false;
  }
  data->x += data->dx; data->y += data->dy;
 }
 ++count; data->FUN_00944C90();
}
