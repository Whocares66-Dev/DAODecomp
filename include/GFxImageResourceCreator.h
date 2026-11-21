#pragma once
class GRefCountBaseImpl { public: void AddRef(); };
class GFxResource : public GRefCountBaseImpl { public: void Release(); GFxResource* FUN_00913D70(void*, int); };
class GFxResourceData {
public:
    class DataInterface {
    public:
        virtual ~DataInterface();
        virtual void FUN_009CED30(void* key);
        virtual void FUN_0095EB50(void* value);
        virtual bool FUN_0091E4B0(GFxResource**, GFxResource**, void*) = 0;
    };
};
struct ResourceData;

class GFxImageResourceCreator : public GFxResourceData::DataInterface {
public:
    virtual ~GFxImageResourceCreator();
    static ResourceData* FUN_0091E5B0(ResourceData*, void*);
    virtual bool FUN_0091E4B0(GFxResource**, GFxResource**, void*);
};

namespace GMemory {
void* __stdcall Alloc(unsigned);
}

struct Data { char pad0[0x10]; void* p10; int p14; char pad18[8]; int p20; char pad24[4]; int p28,p2c; char pad30[4]; int p34; char pad38[12]; char p44; };

struct Args { int a,b,c; GFxResource** out; int d,e,f,g,h; bool i; };

struct Image { char pad[8]; void (**vtable)(); };

struct Loader { virtual void f0(); virtual Image* Load(Args*); };

struct ResourceData { GFxResourceData::DataInterface* iface; void* data; };

