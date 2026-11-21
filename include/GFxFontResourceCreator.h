#pragma once

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "GRefCountBaseImpl.h"
#include "GFxResource.h"
namespace GMemory { void* __stdcall Alloc(unsigned); }
class Font;
class GFxFontResource : public GFxResource { public: char padC[0x20]; GFxFontResource(Font* volatile, int) throw(); void* operator new(unsigned n) { return GMemory::Alloc(n); } };

class Font { public:
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual unsigned f34(); virtual char* f38(); virtual bool f3c();
 char pad4[0x18]; unsigned flags;
};

struct ResEntry { GFxResource* resource; int value; };

class FUN_0091D7F0_Object { public: volatile unsigned count; ResEntry* entries; char pad8[0x14]; volatile bool active; void FUN_0091D7F0(ResEntry*, unsigned); };

struct Node { int unk0; Font* font; unsigned index; Node* next; };

struct Data { char pad0[0xb0]; Node* head; };

struct Link { char pad0[0x1c]; Data* data; };

struct Container { char pad0[0x10]; Link* link; char pad14[8]; FUN_0091D7F0_Object table; };

struct Item { char pad0[0x1c]; Container* container; };

struct Context { char pad0[0x48]; Item** items; unsigned count; };

class GFxResourceData { public: class DataInterface { public: virtual ~DataInterface() {} virtual void FUN_009CED30(void*); virtual void FUN_0095EB50(void*); virtual bool FUN_0091E620(Font*, ResEntry*, Context*) = 0; }; };
class GFxFontResourceCreator : public GFxResourceData::DataInterface {
public:
    virtual bool FUN_0091E620(Font*, ResEntry*, Context*);
};

