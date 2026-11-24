// the old SynchSafePointerList stand-ins until this unit's target-class views leave fake std (dev/2026-11-24-cluster-SP.md)
#define DAO_SSPL_LEGACY
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
// Isolate incompatible dependency snapshots in the verified list headers.
#define vector HolderVector
#define Mutex HolderMutex
#define SynchSafePointerListBase HolderListBase
#include "Multithreading/SynchSafePointerListBase.h"
#undef SynchSafePointerListBase
#undef Mutex
#undef vector

#define vector PointerListVector
#define SafePointer ListSafePointer
#include "Multithreading/SynchSafePointerList.h"
#undef SafePointer
#undef vector

namespace std {
template <class T>
struct vector {
    int pad[4];
    vector(int alloc = 0);
    ~vector();
};
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Multithreading {
// This specialization retains the owning handle's two-word representation.
template <> class SynchSafePointer<int> {
public:
    int pad;
    int pad2;
    SynchSafePointer(void* object = 0);
    SynchSafePointer<int>& operator=(void* object);
    ~SynchSafePointer();
};

}

namespace General {
struct SafePointer {
    SafePointer(void* object = 0);
    ~SafePointer();
    void* Assign(void* target);
};
}

namespace Graphics {


struct DeviceStatePair {
    unsigned first;
    unsigned second;
};

struct MaterialSamplerState;

class MaterialState : public Multithreading::SynchSafePointerList<MaterialState>, public IMemoryFootprint {
public:
    MaterialState(void* device);
    virtual ~MaterialState();
    virtual void GetMemoryFootprint(int* a, int* b);
    std::wstring name;
    bool flag24;
    char pad24[3];
    std::vector<DeviceStatePair> deviceStates;
    std::vector<MaterialSamplerState> samplerStates;
    void* device48;
    unsigned serial4c;
    unsigned short word50;
    char pad52[2];
    Multithreading::SynchSafePointer<int> ssp54;
    General::SafePointer sp5c;
    int pad60;
    static unsigned s_nextId;
};
}

// FUNCTION: 0x004FB6B0
Graphics::MaterialState::MaterialState(void* device)
{
    ssp54 = 0;
    device48 = device;
    flag24 = true;
    serial4c = s_nextId;
    s_nextId++;
    sp5c.Assign(this);
    word50 = 0;
}
