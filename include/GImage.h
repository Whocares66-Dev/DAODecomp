#pragma once
#include "GRefCountBase.h"
#include "GRefCountImpl.h"
#include <string.h>
#include <new>
struct GArrayDataBase { int a,b,c; GArrayDataBase() : a(0), b(0), c(0) {} void Clear() throw(); };
class GImageBase { public: int unk10, unk14, unk18, unk1C; void* unk20; unsigned unk24; int unk28; GArrayDataBase unk2C; GImageBase() {} GImageBase(const GImageBase&); };
class GImage : public GRefCountBase<GImage>, public GImageBase {
public:
 struct RefCountOps {
  void (__thiscall *addRef)(GImage*) throw();
  void (__fastcall *release)(GImage*, int);
 };
 GImage(const GImageBase&); GImage(const GImage&); GImage(); GImage(int, unsigned, unsigned) throw();
 virtual ~GImage();
 static GImage* __stdcall Create(int, unsigned, unsigned);
 void* operator new(unsigned size) throw() { GImage* p = (GImage*)GMemory::Alloc(size); if (p) { GRefCountBaseImpl::InitNewRefCountMem(p); } return p; }
};
