#pragma once
#include <GASExecuteTag.h>
class GRenderer { public: class Cxform { public: int data[8]; Cxform() throw(); }; };
class GMatrix2D { public: int data[6]; void SetIdentity() throw(); };
namespace GMemory { void __stdcall Free(void*); }
struct Ref { char pad[8]; struct VTable { void* unk0; void (__fastcall *release)(Ref*, int); } *vt; };
struct Entry { char pad[16]; Ref* ref; };
struct RefPtr { Ref* p; ~RefPtr() throw() { Ref* r=p; if (r) r->vt->release(r,0); } };
struct Array {
 Entry** data; unsigned size; unsigned capacity;
 __forceinline void clear() {
  unsigned v = capacity; unsigned flags = v >> 30; unsigned char high = (unsigned char)(flags >> 1); size = 0;
  if (!flags || (((high & 1) == 0 || (v & 0x3fffffff) <= 0) && !(flags & 1))) {
   capacity = v & 0xc0000000; if (data) GMemory::Free(data); data = 0;
  }
 }
 ~Array() throw() { clear(); if (data) GMemory::Free(data); }
};
struct GFxSprite;
class GFxPlaceObject2 : public GASExecuteTag {
public:
 virtual void NoOp_4(void* param);
 virtual void vf0C(void*);
 virtual void vf10(void*, int);
 virtual void vfunction9(unsigned* param_1);
 GFxPlaceObject2();
 void FUN_0094D950(int* field, int* param, int mode);
 void FUN_0094ECC0(GFxSprite*, int);
 GFxPlaceObject2* ScalarDeletingDtor(unsigned flags);
 virtual ~GFxPlaceObject2() throw();
 int unk4; void* unk8;
 GRenderer::Cxform colorTransform;
 GMatrix2D matrix;
 int unk44; float unk48; unsigned field_0x4C; int unk50;
 unsigned short unk54; unsigned char unk56, unk57;
 RefPtr unk58; int unk5C; Array arr;
};
