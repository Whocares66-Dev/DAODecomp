#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)
struct GMutex { char data[0x1c]; void Lock(); void Unlock(); ~GMutex() throw(); };
struct GWaitCondition { ~GWaitCondition() throw(); };


struct GMemory { static void __stdcall Free(void*); };
struct GLock { char data[0x14]; ~GLock(); };
void __fastcall FUN_0091D880(int*);

struct FUN_0091DA20 { char data[0x24]; ~FUN_0091DA20(); };
struct Array { void* p; char pad[8]; void FUN_00918730(int); ~Array() throw() { FUN_00918730(0); if (p) GMemory::Free(p); } };
struct ResourcePtr { GFxResource* p; ~ResourcePtr() throw() { if (p) p->Release(); } };
struct GFxMovieDefImpl { struct BindTaskData : GRefCountBaseImpl { ResourcePtr resource; char pad14[8]; FUN_0091DA20 entries; Array array40; GLock lock; Array array60; char pad6c[4]; GMutex mutex; GWaitCondition condition; ~BindTaskData() throw(); }; };
// Cleans up binding resources and synchronization objects.
// FUNCTION: 0x00919B80
GFxMovieDefImpl::BindTaskData::~BindTaskData() throw() { mutex.Lock(); FUN_0091D880((int*)&entries); mutex.Unlock(); }

