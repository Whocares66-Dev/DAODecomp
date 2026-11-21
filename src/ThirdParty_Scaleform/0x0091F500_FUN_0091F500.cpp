#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); char pad[12]; };
struct RefVtable { void* unk0; void (__fastcall *release)(void*, int); };
struct Ref { char pad[8]; RefVtable* vt; };
struct Ptr { Ref* p; ~Ptr() { if (p) p->vt->release(p, 0); } };
struct Block { char pad[8]; LONG refs; };
struct Array { void* p; void FUN_00918730(int); ~Array() { FUN_00918730(0); if (p) GMemory::Free(p); } };
struct BlockPtr { Block* p; ~BlockPtr() { Block* q = p; LONG n = InterlockedExchangeAdd(&q->refs,-1) - 1; if (!n) GMemory::Free(q); } };
class GFxLoadStates : public GRefCountBaseImpl { public: Ptr a0,a1,a2,a3,a4,a5,a6,a7,a8,a9,a10,a11; BlockPtr b; int unk44; Array arr; virtual ~GFxLoadStates() throw(); };
// Destroys the load states and releases their references.
// FUNCTION: 0x0091F500
GFxLoadStates::~GFxLoadStates() throw() {}

