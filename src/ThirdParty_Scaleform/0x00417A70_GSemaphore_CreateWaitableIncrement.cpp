class GWaitable {};

__forceinline void* operator new(unsigned int, void* p) throw() { return p; }

class GSemaphoreWaitableIncrement {
public:
    int unk0;
    int unk4;
    int unk8;
    GSemaphoreWaitableIncrement(GWaitable* waitable, int increment);
};

class GSemaphore {
public:
    GWaitable* CreateWaitableIncrement(int increment);
};

namespace GMemory {
    void* __stdcall Alloc(unsigned int size);
}

// FUNCTION: 0x00417A70
GWaitable* GSemaphore::CreateWaitableIncrement(int increment) {
    GSemaphoreWaitableIncrement* result = (GSemaphoreWaitableIncrement*)GMemory::Alloc(0x20);
    if (result != 0) {
        result->unk4 = 0x56471e89;
        result->unk8 = 0x9fe1234a;
        result = new (result) GSemaphoreWaitableIncrement((GWaitable*)this, increment);
        return (GWaitable*)result;
    }
    return 0;
}
