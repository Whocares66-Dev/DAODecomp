#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

class SynchSafePointer {
public:
    int unk[4];
};
}

namespace std {
template<class T>
struct vector {
    int pad[4];
    ~vector();
};
}

namespace Graphics {

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialManager : public IMemoryFootprint {
public:
    std::vector<Multithreading::SynchSafePointer> IMemoryFootprint_data;
    Multithreading::Mutex lock;
    virtual ~MaterialManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void PurgeExpired();
};

}

// FUNCTION: 0x004F7DB0
Graphics::MaterialManager::~MaterialManager()
{
}
