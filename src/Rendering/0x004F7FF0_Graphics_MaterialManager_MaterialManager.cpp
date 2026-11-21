#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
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
    vector(int unused);
    ~vector();
};
}

namespace Graphics {



class MaterialManager : public IMemoryFootprint {
public:
    std::vector<Multithreading::SynchSafePointer> IMemoryFootprint_data;
    Multithreading::Mutex lock;
    MaterialManager();
    virtual ~MaterialManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void PurgeExpired();
};

}

// FUNCTION: 0x004F7FF0
Graphics::MaterialManager::MaterialManager()
    : IMemoryFootprint_data(0), lock(true, 0)
{
}
