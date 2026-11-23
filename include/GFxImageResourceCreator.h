#pragma once
#include "GRefCountBaseImpl.h"
class GFxResource : public GRefCountBaseImpl { public: void Release(); GFxResource* FUN_00913D70(void*, int); };
#include "GFxResourceData/DataInterface.h"
struct ResourceData;

class GFxImageResourceCreator : public GFxResourceData::DataInterface {
public:
    virtual ~GFxImageResourceCreator();
    static ResourceData* FUN_0091E5B0(ResourceData*, void*);
    virtual bool vf0C(void*, void*, void*);
};

namespace GMemory {
void* __stdcall Alloc(unsigned);
}

struct Data { char pad0[0x10]; void* p10; int p14; char pad18[8]; int p20; char pad24[4]; int p28,p2c; char pad30[4]; int p34; char pad38[12]; char p44; };

struct Args { int a,b,c; GFxResource** out; int d,e,f,g,h; bool i; };

struct Image { char pad[8]; void (**vtable)(); };

struct Loader { virtual void f0(); virtual Image* Load(Args*); };

struct ResourceData { GFxResourceData::DataInterface* iface; void* data; };

