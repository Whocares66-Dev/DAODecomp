#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

class SynchSafePointer {
public:
    int unk[2];
    ~SynchSafePointer();
    void Release();
};
}

namespace std {
template<class T>
struct vector {
    int pad[4];
    vector(int unused);
    ~vector();
    void push_back(void* value);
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
    void AddMaterial(Multithreading::SynchSafePointer handle);
};

}

// FUNCTION: 0x004F80F0
void Graphics::MaterialManager::AddMaterial(Multithreading::SynchSafePointer handle)
{
    IMemoryFootprint_data.push_back(&handle);
}
