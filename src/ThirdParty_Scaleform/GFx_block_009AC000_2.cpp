#include <windows.h>
#include <math.h>
#include <new>

struct Target;
struct Ops { void* unk0; void (__fastcall *unk4)(Target*, int); };
struct Target { int unk0[2]; Ops* unk8; };
struct Slot { int unk0; Target* unk4; };
typedef struct {
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void vf14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48();
    int unk4[4]; Slot* unk14;
    void FUN_009AE860();
} Object;
// Calls the virtual method and clears the referenced slot.

namespace GMemory { void __stdcall Free(void*); }
struct Ref { int count; char unk4; };
struct Item;
struct ItemOps { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct Item { int unk0, unk4; ItemOps* unk8; };
struct Context { char pad0[0xac4]; Ref* unk30; Item* unk34; };
// Clears an expired reference and returns its associated object.

namespace GMemory { void __stdcall Free(void*); }
struct GValue { int type; int pad; double number; };
struct GInterface { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(const char*, GValue*, int); };
struct GTarget { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(void*); };
struct GOwner { virtual void f00(); virtual void f04(); virtual void f08(void*); };
struct GData { int a,b; GOwner* owner; };
struct GRef { int a,b; LONG refs; int data; };
struct GInput { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual GData* f48(); void FUN_0097B3D0(GRef**); };
int** __fastcall FUN_0090F280(int**);
namespace _anon_2DF6E4B4 { class StatusWindowLoader { char pad[0x34]; GTarget* target; GInterface** iface; public: void FUN_009AEBF0(int, GInput*); }; }
// Updates the status window state and notifies the script interface.

struct Entry { unsigned flags; int unk4; int start; int unkC[5]; int length; };
struct Array { Entry** entries; int count; };
__forceinline int Compare(Entry* e, int value) {
 unsigned char flag = (e->flags >> 31) & 1;
 int start = e->start;
 if (flag && (start &= 0xffffff) == 0xffffff) start = -1;
 if (value >= start) {
  int length = flag ? *((unsigned char*)&e->start + 3) : e->length;
  if (value < start + length) return 0;
 }
 return start - value;
}
// Searches the entry ranges for the supplied position.

struct Obj { int unk0; int unk4; };
int FUN_009AF480(int a, int b, int c);

struct DataInit {
    volatile unsigned int w0; volatile float f04, f08, f0c, f10; volatile unsigned int w14;
    volatile float f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44, f48, f4c, f50, f54, f58;
    volatile unsigned int w5c; volatile unsigned char b60;
    DataInit();
};

// Initializes the Scaleform data block, including its -1.0f field at +0x48.

template<class T> struct GPoint { T x,y; };
__forceinline float Round(float v) { return (float)floor((float)(v+0.5)); }
__forceinline void Snap(GPoint<float>& p) { p.x=Round(p.x); p.y=Round(p.y); }
class GMatrix2D { public: void Transform(GPoint<float>*, const GPoint<float>&) const; };
namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GFxDrawingContext { public: int unk0,unk4; unsigned unk8; int padC[33]; static void* operator new(unsigned n) throw() { GFxDrawingContext* v=(GFxDrawingContext*)GMemory::Alloc(n); if(v) { v->unk4=0x56471e89; v->unk8=0x9fe1234a; } return v; } GFxDrawingContext() throw(); void FUN_009DB780(float,float); void FUN_009DB7B0(float,float); void FUN_009DB970(); void FUN_009DBB50(void*); };
class ScaleformObject { public: char pad0[0xc4]; GFxDrawingContext *unkC4; void FUN_009AFA30(float,float,float,float,float*,int,int,void*,GMatrix2D*,GMatrix2D*); };
// Draws rectangles for an underline pattern within a clipping rectangle.

// From src/ThirdParty_Scaleform/0x009AE860_FUN_009AE860.cpp
// FUNCTION: 0x009AE860
void Object::FUN_009AE860() {
    unk48();
    Target** slot = &unk14->unk4;
    if (*slot) (*slot)->unk8->unk4(*slot, 0);
    *slot = 0;
}

// From src/ThirdParty_Scaleform/0x009AE9F0_FUN_009AE9F0.cpp
// FUNCTION: 0x009AE9F0
Item** __fastcall FUN_00966F30(Context* self, void*, Item** out) {
    if (self->unk34 && !self->unk30->unk4) {
        Ref* ptr = self->unk30;
        if (ptr && --ptr->count == 0) GMemory::Free(ptr);
        self->unk30 = 0;
        self->unk34 = 0;
    }
    Item* item = self->unk34;
    if (item) {
        item->unk8->first(item);
        item->unk8->first(item);
    }
    *out = item;
    if (item) item->unk8->second(item, 0);
    return out;
}

// From src/ThirdParty_Scaleform/0x009AEBF0_FUN_009AEBF0.cpp
// FUNCTION: 0x009AEBF0
void _anon_2DF6E4B4::StatusWindowLoader::FUN_009AEBF0(int unused, GInput* input) {
 if (input) {
  GData* data = input->f48();
  if (data->owner) data->owner->f08(data);
  GRef* ref;
  FUN_0090F280((int**)&ref);
  input->FUN_0097B3D0(&ref);
  target->f54(&ref->data);
  GRef* saved = ref;
  if (InterlockedExchangeAdd(&saved->refs, -1) - 1 == 0) GMemory::Free(saved);
 } else target->f54(0);
 if (*iface) { GValue v; v.type=3; v.number=2.0; (*iface)->f2c("_global.gfx_ime_status_window_state", &v, 1); }
}

// From src/ThirdParty_Scaleform/0x009AF3F0_FUN_009AF3F0.cpp
// FUNCTION: 0x009AF3F0
int FUN_009AF3F0(Array* a, int* key) {
 int first = 0;
 int count = a->count;
 if (count > 0) {
  int value = *key;
  Entry** entries = a->entries;
  do {
   int half = count >> 1;
   int mid = first + half;
   if (Compare(entries[mid], value) < 0) {
    first = mid + 1;
    count -= half + 1;
   } else count = half;
  } while (count > 0);
 }
 return first;
}

// From src/ThirdParty_Scaleform/0x009AF850_FUN_009AF850.cpp
// FUNCTION: 0x009AF850
int FUN_009AF850(Obj* p, int b, int c) {
    int r = FUN_009AF480((int)p, b, c);
    if (r == p->unk4) return r + (~0);
    return r;
}

// From src/ThirdParty_Scaleform/0x009AF880_FUN_009AF880.cpp
// FUNCTION: 0x009AF880
DataInit::DataInit()
    : w0(0), f04(0.0f), f08(0.0f), f0c(0.0f), f10(0.0f), w14(0),
      f18(0.0f), f1c(0.0f), f20(0.0f), f24(0.0f), f28(0.0f), f2c(0.0f),
      f30(0.0f), f34(0.0f), f38(0.0f), f3c(0.0f), f40(0.0f), f44(0.0f),
      f48(-1.0f), f4c(0.0f), f50(0.0f) {
    w5c = 0; f54 = 0.0f; b60 = 0; f58 = 0.0f;
}

// From src/ThirdParty_Scaleform/0x009AFA30_FUN_009AFA30.cpp
// FUNCTION: 0x009AFA30
void ScaleformObject::FUN_009AFA30(float x,float y,float height,float width,float* clip,int length,int style,void* color,GMatrix2D* m1,GMatrix2D* m2) {
 __declspec(align(64)) struct { union { GPoint<float> raw; double patternWidth; }; GPoint<float> p,q,r,q5,r5; double step,end; } l;
 GPoint<float> ends,origin;
 origin.x = clip[0] >= x ? clip[0] : (clip[2] <= x ? clip[2] : x);
 origin.y = clip[1] >= y ? clip[1] : (clip[3] <= y ? clip[3] : y);
 l.raw.x = x + (float)length;
 if (style != 2) l.raw.y = y + height; else l.raw.y = y + (height + height);
 l.p.x = clip[0] >= l.raw.x ? clip[0] : (clip[2] <= l.raw.x ? clip[2] : l.raw.x);
 l.p.y = clip[1] >= l.raw.y ? clip[1] : (clip[3] <= l.raw.y ? clip[3] : l.raw.y);
 ((volatile GPoint<float>&)ends).x=l.p.x; ((volatile GPoint<float>&)ends).y=l.p.y; Snap(ends);
 if (!unkC4) { GFxDrawingContext *v = new GFxDrawingContext; if (unkC4) ((void (__fastcall **)(GFxDrawingContext*,unsigned))unkC4->unk8)[1](unkC4,0); unkC4=v; }
 unkC4->FUN_009DBB50(color);
 float factor = style == 3 ? 2.0f : 1.0f;
 switch(style) {
 case 1: case 2:
 unkC4->FUN_009DB780(origin.x,origin.y); unkC4->FUN_009DB7B0(ends.x,origin.y); unkC4->FUN_009DB7B0(ends.x,ends.y); unkC4->FUN_009DB7B0(origin.x,ends.y); unkC4->FUN_009DB7B0(origin.x,origin.y); unkC4->FUN_009DB970(); return;
 case 3: case 4: {
 float cur=origin.x; l.end=ends.x; if(ends.x>cur) { l.patternWidth=factor*width; l.step=l.patternWidth+l.patternWidth; do {
 l.p.x=cur; l.p.y=ends.y; m1->Transform(&l.q,l.p); l.p.x=Round(l.q.x); l.p.y=Round(l.q.y); m2->Transform(&l.r,l.p); l.p.x=Round(l.r.x); l.p.y=Round(l.r.y); cur=l.p.x;
 unkC4->FUN_009DB780(l.p.x,origin.y); unkC4->FUN_009DB7B0((float)(l.p.x+l.patternWidth),origin.y); unkC4->FUN_009DB7B0((float)(l.p.x+l.patternWidth),ends.y); unkC4->FUN_009DB7B0(l.p.x,ends.y); unkC4->FUN_009DB7B0(l.p.x,origin.y); unkC4->FUN_009DB970(); cur=(float)(cur+l.step);
 } while(cur<l.end); } return; }
 case 5: { l.step=ends.x; for(int i=0;i<2;++i) { float cursor=i*width+origin.x; if(cursor<l.step) { l.end=width+width; do { l.raw.x=cursor; l.raw.y=origin.y; m1->Transform(&l.q5,l.raw); l.raw.x=Round(l.q5.x); l.raw.y=Round(l.q5.y); m2->Transform(&l.r5,l.raw); l.raw.x=Round(l.r5.x); l.raw.y=Round(l.r5.y); cursor=l.raw.x;
 unkC4->FUN_009DB780(l.raw.x,l.raw.y); unkC4->FUN_009DB7B0(l.raw.x+width,l.raw.y); unkC4->FUN_009DB7B0(l.raw.x+width,l.raw.y+height); unkC4->FUN_009DB7B0(l.raw.x,l.raw.y+height); unkC4->FUN_009DB7B0(l.raw.x,l.raw.y); unkC4->FUN_009DB970(); cursor=(float)(cursor+l.end); } while(cursor<l.step); } origin.y+=height; } }
 }
}
