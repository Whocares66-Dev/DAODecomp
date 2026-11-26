#include "gfx/GRefCount.h"
#include <new>
#include "GFxTextEditorKit.h"  // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"
#include <string.h>
#include "GFxLineStyle.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct GFxEditHost { char pad[0x11c]; GFxTextEditorKit* kit; GFxTextEditorKit* GetKit(); };
struct KitRel { int pad[2]; void (__fastcall **vt)(KitRel*, int); };

// Lazily creates the text editor kit stored at +0x11c.

#pragma intrinsic(_ReadWriteBarrier)


struct Entry {
    int unk0, unk4, unk8, unkC, unk10, unk14;
    char pad18[12];
    char unk24;
};

class GFxArrayData {
public:
    Entry* data;
    unsigned size;
    unsigned capacity;

    void FUN_00979560(unsigned n);
    void FUN_00991A30(unsigned n);

    __forceinline void ReserveZero(unsigned cap) {
        unsigned count = cap & 0x3fffffff;
        if (!(cap >> 30) ||
            ((!((unsigned char)(cap >> 31) & 1) || count <= 0) &&
             !((unsigned char)(cap >> 30) & 1))) {
            capacity = cap & 0xc0000000;
            if (data)
                GMemory::Free(data);
            data = 0;
        }
    }
};

// Resizes the array and initializes the entries added at its end.

struct RefThing { int refCount; void FUN_00924950(); };
struct Inner { int value; };
struct WrapperSource { Inner* inner; RefThing** ref; };
struct Wrapper { int value; RefThing* ref; void Assign(const WrapperSource& source); };
// Forwards reference-counted assignment and releases the old reference.

struct Rect { float x1,y1,x2,y2; };
__forceinline unsigned cv(float f) { return (unsigned)f; }
class ObjectView {
public:
 char pad0[0x40]; unsigned unk40; Rect unk44; unsigned unk54; char pad58[0x48]; unsigned char unkA0; char padA1[0x57]; Rect unkF8; char pad108[0x40]; unsigned short unk148; char pad14A[2]; unsigned char unk14C,unk14D,unk14E;
 bool FUN_00991780(); unsigned FUN_00991880(); unsigned FUN_009918A0(); bool FUN_00991C00(unsigned); bool FUN_00991C50(unsigned);
 void FUN_00991E80(const Rect&, int);
};
// Updates the view rectangle and refreshes its layout when needed.

struct Ptr;
struct Ref { void (__thiscall *AddRef)(Ptr*); };
struct Ptr { int pad[2]; Ref* ref; };
struct Item { int data[10]; Ptr* ptr; char flag; };
class Array {
public:
 Item* data; unsigned size;
 void FUN_009244B0(unsigned);
 void FUN_00992460(unsigned, const Item&);
};
// Inserts an item into the array, retaining its referenced object.

struct Data { char data[0x28]; __forceinline ~Data(); };
struct RefCountedObject;
void __fastcall FUN_009CEB60(Data*);
void __fastcall FUN_00948990(RefCountedObject*);
void __fastcall FUN_00947A50(void*);
void __fastcall FUN_00991A30(void*);
__forceinline Data::~Data() { FUN_009CEB60(this); }
struct RefHolder { RefCountedObject* p; __forceinline ~RefHolder() { if (p) FUN_00948990(p); } };
struct Buffer { void* p; char pad[0x18]; __forceinline ~Buffer() { ((void (__thiscall *)(void*, int))FUN_00947A50)(this, 0); if (p) GMemory::Free(p); } };
class GFxDrawingContext : public GRefCountBaseImpl {
public:
 RefHolder unk10; char pad14[0x1c]; Buffer unk30; Data unk4C; GFxLineStyle unk74;
 __forceinline virtual ~GFxDrawingContext() throw() {}
};
// Destroys the embedded drawing context and releases its containing buffer.

// From src/ThirdParty_Scaleform/0x009914D0_FUN_009914D0.cpp
// FUNCTION: 0x009914D0
GFxTextEditorKit* GFxEditHost::GetKit() {
 if (!kit) {
  GFxTextEditorKit* k;
  int* m = (int*)GMemory::Alloc(0x68);
  if (m) { m[1] = 0x56471e89; m[2] = 0x9fe1234a; k = ::new(m) GFxTextEditorKit((Arg*)this); }
  else k = 0;
  if (kit) { KitRel* o = (KitRel*)kit; o->vt[1](o, 0); }
  kit = k;
 }
 return kit;
}

// From src/ThirdParty_Scaleform/0x00991A30_FUN_00991A30.cpp
// FUNCTION: 0x00991A30
void GFxArrayData::FUN_00991A30(unsigned n) {
    unsigned cap = capacity;
    unsigned old = size;
    unsigned count = cap & 0x3fffffff;
    size = n;

    if (n == 0) {
        ReserveZero(cap);
    } else if (n > count || n <= (count >> 1)) {
        FUN_00979560(n + (n >> 2));
    }

    _ReadWriteBarrier();
    if (old < n) {
        unsigned offset = old * sizeof(Entry);
        unsigned remaining = n - old;
        do {
            Entry* p = (Entry*)((char*)data + offset);
            if (p) {
                p->unk0 = -1;
                p->unk4 = 0;
                p->unk8 = -1;
                p->unkC = 0;
                p->unk10 = 0;
                p->unk14 = 0;
                p->unk24 = 0;
            }
            offset += sizeof(Entry);
        } while (--remaining);
    }
}

// From src/ThirdParty_Scaleform/0x00991DA0_FUN_00991DA0.cpp
// FUNCTION: 0x00991DA0
void Wrapper::Assign(const WrapperSource& source) {
    value = source.inner->value;
    RefThing** p = source.ref;
    if (*p) ++(*p)->refCount;
    if (ref) ref->FUN_00924950();
    ref = *p;
}

// From src/ThirdParty_Scaleform/0x00991E80_FUN_00991E80.cpp
// FUNCTION: 0x00991E80
void ObjectView::FUN_00991E80(const Rect& r, int mode) {
 if (r.x1 != unkF8.x1 || r.x2 != unkF8.x2 || r.y1 != unkF8.y1 || r.y2 != unkF8.y2) {
  unsigned w = cv(unkF8.x2-unkF8.x1);
  unsigned h = cv(unkF8.y2-unkF8.y1);
  float a = r.x1, b = r.y1, c = r.x2, d = r.y2;
  unkF8.x1 = a; unkF8.y1 = b; unkF8.x2 = c; unkF8.y2 = d;
  volatile Rect tmp; tmp.x1 = unkF8.x1; tmp.y1 = unkF8.y1; tmp.x2 = unkF8.x2; tmp.y2 = unkF8.y2;
  tmp.x1 += 40.0; tmp.x2 -= 40.0; tmp.y1 += 40.0; tmp.y2 -= 40.0;
  unk44.x1 = tmp.x1; unk44.y1 = tmp.y1; unk44.x2 = tmp.x2; unk44.y2 = tmp.y2;
  if (mode == 1) {
   unsigned char flags = unk14C;
   if (!(flags & 0x30) && (w == cv(unkF8.x2-unkF8.x1) || (!(unk14D & 8) && !(flags & 3) && !FUN_00991780())) && (h == cv(unkF8.y2-unkF8.y1) || ((flags >> 2 & 3) == 0) || ((flags >> 2 & 3) == 1))) {
    ++unk148;
    unsigned n = FUN_00991880(); if (unk54 > n) FUN_00991C00(n);
    n = FUN_009918A0(); if (unk40 > n) FUN_00991C50(n);
    unkA0 |= 1;
   } else unk14E |= 2;
  }
 }
}

// From src/ThirdParty_Scaleform/0x00992460_FUN_00992460.cpp
// FUNCTION: 0x00992460
void Array::FUN_00992460(unsigned index, const Item& item) {
 FUN_009244B0(size + 1);
 if (index < size - 1) memmove(data + index + 1, data + index, (size - index - 1) * sizeof(Item));
 Item* dst = data + index;
 if (dst) { memcpy(dst->data, item.data, sizeof(item.data)); Ptr* p = item.ptr; if (p) p->ref->AddRef(p); dst->ptr = item.ptr; dst->flag = item.flag; }
}

// From src/ThirdParty_Scaleform/0x00993B80_FUN_00993B80.cpp
// FUNCTION: 0x00993B80
void __fastcall FUN_00993B80(char* p) {
 ((GFxDrawingContext*)(p + 0x1c))->GFxDrawingContext::~GFxDrawingContext();
 ((void (__thiscall *)(void*, int))FUN_00991A30)(p, 0);
 if (*(void**)p) GMemory::Free(*(void**)p);
}
