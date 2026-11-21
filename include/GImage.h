#pragma once
#include <string.h>
#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*) throw(); }
class GImage;
struct GImageVTable { void* unk0; void (__fastcall *unk4)(GImage*, int); };
class GRefCountBaseImpl { public: GRefCountBaseImpl(); virtual ~GRefCountBaseImpl() throw(); };
template<class T> class GRefCountBase : public GRefCountBaseImpl { public: int unk4; GImageVTable* unk8; int unkC; };
struct GArrayDataBase { int a,b,c; GArrayDataBase() : a(0), b(0), c(0) {} void Clear() throw(); };
class GImageBase { public: int unk10, unk14, unk18, unk1C; void* unk20; unsigned unk24; int unk28; GArrayDataBase unk2C; GImageBase() {} GImageBase(const GImageBase&); };
class GImage : public GRefCountBase<GImage>, public GImageBase {
public:
 GImage(const GImageBase&); GImage(const GImage&); GImage(); GImage(int, unsigned, unsigned) throw();
 virtual ~GImage();
 static GImage* __stdcall Create(int, unsigned, unsigned);
 void* operator new(unsigned size) throw() { GImage* p = (GImage*)GMemory::Alloc(size); if (p) { p->unk4 = 0x56471e89; p->unk8 = (GImageVTable*)0x9fe1234a; } return p; }
};
