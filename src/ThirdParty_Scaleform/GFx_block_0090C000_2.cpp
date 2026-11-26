#include "GImage.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "GFxState.h"  // verified class header (tools/adopt.py)
#include <string.h>

class GFxSharedState {
public:
    virtual GFxSharedState* GetState();
    virtual void vf04();
    virtual void vf08();
    virtual int vf0C(int);
    int FUN_0090C2E0(int value);
};

// Calls slot 0x0c on the state returned by slot 0, if present.

// Calls virtual slot 0 to get a target object, then forwards its three arguments to the target's slot 4.
struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int a, int b, int c);
};

struct Source {
    virtual Target* GetTarget();
    void Forward(int a, int b, int c);
};

typedef struct {
    virtual void unused();
    virtual void invoke(int, int, int*);
} Interface;

// Calls the object's second virtual function with the remaining arguments.

struct RCNode { unsigned unk0; int unk4; int refCount; char data[1]; };
struct RCPtr {
    RCNode* p;
 __forceinline const char* GetData() const { return p->data; }
    void Assign(const RCPtr& other);
    void FUN_0090F880(const RCPtr& other);
    void FUN_0090F970(const char* text);
};
bool FUN_0090C3A0(const char*);
// Combines a path prefix and a filename, inserting a separator when needed.

struct File { virtual void f0(); virtual const char* f1(); };
struct JPEG { virtual void f0(); virtual void f1(); virtual void* f2(File*); };
struct PNG { virtual void f0(); virtual void* f1(File*); };
struct Log { char pad[20]; };
void* __stdcall FUN_00419F80(File*, int);
void* __stdcall FUN_0041A660(File*);
void FUN_0090C4E0(char*, const char*, const char*);
// Loads an image using the selected decoder and reports failures.

class GJPEGInput { public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
 virtual unsigned vf14(); virtual unsigned vf18(); virtual int vf1C(unsigned char*); virtual void vf20(); virtual void vf24(); virtual char vf28();
};
class GFxJpegSupport { public: GImage* FUN_0090CB20(GJPEGInput*); };
__forceinline int ReadRow(GJPEGInput* p, unsigned char* row) { return p->vf1C(row); }
// Reads image scanlines from the supplied decoder into a new image.

class Stub {
public:
    virtual void unused();
    virtual void invoke(int, int, int*);
    Stub* GetDword_0x4();
};

// Invokes the wrapped object's second virtual method when present.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct GFxUnknown {
 virtual ~GFxUnknown();
 virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
 virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
 virtual void add(void*); virtual void remove(void*);
 LONG refs;
 __forceinline void AddRef() { InterlockedExchangeAdd(&refs, 1); }
 __forceinline void Release() { if (InterlockedExchangeAdd(&refs, -1) - 1 == 0) delete this; }
};
struct GFxAux { int pad[2]; void** vtable; };
struct GFxObject { int pad[4]; int unk10; GFxUnknown* unk14; GFxAux* unk18; void FUN_0090D3B0(GFxUnknown*); };
__forceinline void Assign(GFxUnknown*& dest, GFxUnknown* p) {
 if (p) p->AddRef();
 if (dest) dest->Release();
 dest = p;
}
// Updates the associated object and its reference count.

struct ResourcePair {
    GFxResource* first;
    GFxResource* second;
    void Set(GFxResource* param1, GFxResource* param2);
};

struct Slot { GFxResource* ref; unsigned value; };
struct SlotOwner { volatile unsigned count; Slot* slots; int pad08[5]; volatile bool valid; void FUN_0090D660(GFxResource** out, unsigned index); void FUN_0091D7F0(GFxResource**, unsigned); };

struct PointerArray { void FUN_0090D8C0(void**); };
class GFxMovieDefImpl;
struct MovieData { int pad[4]; GFxResource* resource; };
class GFxMovieDefImpl { public: int pad[2]; void*** unk8; int padC[4]; MovieData* unk1C; };
class GFxFontLib : public GFxState { public: PointerArray* fontData; void AddFontsFrom(GFxMovieDefImpl*, bool); };
__forceinline void AddResource(GFxFontLib* owner, GFxMovieDefImpl* volatile& slot, GFxResource* resource) {
    if (resource) ((GFxResource*)resource)->AddRef();
    slot = (GFxMovieDefImpl*)resource;
    owner->fontData->FUN_0090D8C0((void**)&slot);
    if (resource) resource->Release();
}

struct Key { char* value; };
struct FUN_0090DA20_Type { char* value; bool Compare(const Key& other) const; };
// Compares the strings at offset 0xC in the referenced objects.

// From src/ThirdParty_Scaleform/0x0090C2E0_FUN_0090C2E0.cpp
// FUNCTION: 0x0090C2E0
int GFxSharedState::FUN_0090C2E0(int value)
{
    GFxSharedState* state = GetState();
    if (state)
        return state->vf0C(value);
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090C300_FUN_0090C300.cpp
// FUNCTION: 0x0090C300
void Source::Forward(int a, int b, int c)
{
    Target* t = GetTarget();
    if (t)
        t->v4(a, b, c);
}

// From src/ThirdParty_Scaleform/0x0090C4E0_FUN_0090C4E0.cpp
// FUNCTION: 0x0090C4E0
void FUN_0090C4E0(char* p, int value, int arg)
{
    Interface* object = p ? (Interface*)(p - 0x14) : 0;
    object->invoke(0x12, value, &arg);
}

// From src/ThirdParty_Scaleform/0x0090C580_FUN_0090C580.cpp
// FUNCTION: 0x0090C580
void FUN_0090C580(RCPtr* out, RCPtr* input)
{
    RCPtr* name = input + 1;
    if (FUN_0090C3A0(name->GetData())) {
        out->Assign(*name);
        return;
    }
    RCPtr* path = input + 2;
    unsigned length = path->p->unk0 & 0x7fffffff;
    if (length > 0) {
        out->Assign(*path);
        int last = path->GetData()[length - 1];
        if (last != '\\' && last != '/')
            out->FUN_0090F970("/");
        out->FUN_0090F880(*name);
        return;
    }
    out->Assign(*name);
}

// From src/ThirdParty_Scaleform/0x0090C680_FUN_0090C680.cpp
// FUNCTION: 0x0090C680
void* FUN_0090C680(File* file, int type, int mode, Log* log, JPEG* jpeg, PNG* png) {
 void* result = 0;
 switch(type) {
 case 13: result = FUN_00419F80(file, mode == 3 ? 9 : 0); break;
 case 14: result = FUN_0041A660(file); break;
 case 10:
  if (!jpeg) { if (log) FUN_0090C4E0((char*)log + 20, "Unable to load JPEG at URL \"%s\" - libjpeg not included\n", file->f1()); }
  else result = jpeg->f2(file);
  break;
 case 11:
  if (!png) { if (log) FUN_0090C4E0((char*)log + 20, "Unable to load PNG at URL \"%s\" - GFxPNGState not set\n", file->f1()); }
  else result = png->f1(file);
  break;
 default:
  if (log) FUN_0090C4E0((char*)log + 20, "Default image loader failed to load '%s'", file->f1());
 }
 return result;
}

// From src/ThirdParty_Scaleform/0x0090CB20_FUN_0090CB20.cpp
// FUNCTION: 0x0090CB20
GImage* GFxJpegSupport::FUN_0090CB20(GJPEGInput* p) {
 if (!p || p->vf28()) return 0;
 p->vf08();
 GImage* image = GImage::Create(GImageBase::Image_RGB_888, p->vf18(), p->vf14());
 if (image) {
  for (unsigned i = 0; i < p->vf14(); ++i) {
   if (!ReadRow(p, image->GetScanline(i))) {
    image->Release();
    image = 0;
    break;
   }
  }
 }
 p->vf10();
 return image;
}

// From src/ThirdParty_Scaleform/0x0090CDB0_FUN_0090CDB0.cpp
// FUNCTION: 0x0090CDB0
void FUN_0090CDB0(Stub* object, int value, int extra)
{
    Stub* target = object->GetDword_0x4();
    if (target)
        target->invoke(16, value, &extra);
}

// From src/ThirdParty_Scaleform/0x0090D3B0_FUN_0090D3B0.cpp
// FUNCTION: 0x0090D3B0
void GFxObject::FUN_0090D3B0(GFxUnknown* p) {
 if (unk14 != p) {
  if (unk18) ((void (__fastcall *)(GFxAux*, int))unk18->vtable[1])(unk18, 0);
  unk18 = 0; _ReadWriteBarrier();
  if (unk14) unk14->remove(&unk10);
  if (p) p->add(&unk10);
  Assign(unk14, p);
 }
}

// From src/ThirdParty_Scaleform/0x0090D5F0_FUN_0090D5F0.cpp
// FUNCTION: 0x0090D5F0
void ResourcePair::Set(GFxResource* param1, GFxResource* param2)
{
    if (param1 != 0) param1->AddRef();
    if (param2 != 0) param2->AddRef();
    if (first != 0) first->Release();
    if (second != 0) second->Release();
    second = (GFxResource*)param2;
    first = (GFxResource*)param1;
}

// From src/ThirdParty_Scaleform/0x0090D660_FUN_0090D660.cpp
// FUNCTION: 0x0090D660
void SlotOwner::FUN_0090D660(GFxResource** out, unsigned index) {
    if (valid && index < count) {
        Slot* slot = slots + index;
        if (slot->ref) slot->ref->AddRef();
        if (*out) (*out)->Release();
        *out = (GFxResource*)slot->ref;
        out[1] = (GFxResource*)slot->value;
        return;
    }
    FUN_0091D7F0(out, index);
}

// From src/ThirdParty_Scaleform/0x0090D910_GFxFontLib_AddFontsFrom.cpp
// FUNCTION: 0x0090D910
void GFxFontLib::AddFontsFrom(GFxMovieDefImpl* volatile movieDef, bool pinFonts) {
    if (fontData) {
        GFxMovieDefImpl* movie = movieDef; if (!movie) return;
        AddResource(this, movieDef, movie->unk1C->resource);
        if (pinFonts && movie->unk8)
            ((void (__thiscall *)(void*, GFxMovieDefImpl*))(*movie->unk8)[2])(movie->unk8, movie);
    }
}

// From src/ThirdParty_Scaleform/0x0090DA20_FUN_0090DA20.cpp
// FUNCTION: 0x0090DA20
bool FUN_0090DA20_Type::Compare(const Key& other) const {
    return strcmp(value + 12, other.value + 12) == 0;
}
