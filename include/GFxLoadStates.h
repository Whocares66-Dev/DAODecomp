#pragma once
#include "GRefCountBaseImpl.h"
template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
class GFxSharedState { public: virtual void vf00(); virtual ~GFxSharedState(); virtual void vf08(); virtual GRefCountBaseImpl* vfunction3(int); int unk4,unk8; };
class GFxLoaderImpl : public GRefCountBaseImpl, public GFxSharedState { public: int unk1C; GRefCountBaseImpl* unk20; };
class GFxMovieDefBindStates : public GRefCountBaseImpl {
public:
 GRefCountBaseImpl* unk10[8];
 static __forceinline void* operator new(unsigned n) throw() {
 void* p=GMemory::Alloc(n); if(p) { ((int*)p)[1]=0x56471e89; ((unsigned*)p)[2]=0x9fe1234a; } return p;
 }
 GFxMovieDefBindStates(void*) throw();
 GFxMovieDefBindStates(const GFxMovieDefBindStates&) throw();
};
struct RefVtable { void* unk0; void (__fastcall *release)(void*, int); };
struct Ref { char pad[8]; RefVtable* vt; };
template<class T> struct Ptr { T* p; ~Ptr() { if(p) ((Ref*)p)->vt->release(p,0); } };
struct Block { char pad[8]; LONG refs; };
struct BlockPtr { int* p; ~BlockPtr() { Block* q=(Block*)p; LONG n=InterlockedExchangeAdd(&q->refs,-1)-1; if(!n) GMemory::Free(q); } };
struct Array { void* p; int count,capacity; void FUN_00918730(int); ~Array() { FUN_00918730(0); if(p) GMemory::Free(p); } };
class GFxLoadStates : public GRefCountBase<GFxLoadStates> {
public:
 GFxLoadStates() throw();
 GFxLoadStates(GFxLoaderImpl*,GFxSharedState*,GFxMovieDefBindStates*) throw();
 virtual ~GFxLoadStates() throw();
 Ptr<GFxMovieDefBindStates> unk10;
 Ptr<GRefCountBaseImpl> unk14,unk18,unk1C,unk20,unk24,unk28,unk2C,unk30,unk34,unk38;
 Ptr<GFxLoaderImpl> unk3C;
 BlockPtr unk40;
 volatile unsigned char unk44;
 Array arr;
};
