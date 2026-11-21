#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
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
template <class T>
struct SynchSafePointer {
    int pad;
    int pad2;
    SynchSafePointer(void* object = 0);
    SynchSafePointer<T>& operator=(void* object);
    ~SynchSafePointer();
};



class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    std::vector<void*> list;
    unsigned strongCount;
    Mutex mutex;
};

template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    ~SynchSafePointerList();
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
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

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
