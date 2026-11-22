#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace Graphics {
inline IMemoryFootprint::~IMemoryFootprint() {}

struct MaterialState;
}

namespace Multithreading {
template <class T>
struct SynchSafePointer {
    int raw;
    ~SynchSafePointer();
    void MakeWeak();
    void Release();
};
}

namespace std {
template <class T>
struct vector {
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace Graphics {
class MaterialStateManager : public IMemoryFootprint {
public:
    virtual void PurgeExpired();
    virtual ~MaterialStateManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    std::vector<Multithreading::SynchSafePointer<Graphics::MaterialState>> IMemoryFootprint_data;
    Multithreading::SynchSafePointer<Graphics::MaterialState> sp14;
    int pad18;
    Multithreading::SynchSafePointer<Graphics::MaterialState> sp1c;
};
}

// FUNCTION: 0x004FC310
Graphics::MaterialStateManager::~MaterialStateManager()
{
}
