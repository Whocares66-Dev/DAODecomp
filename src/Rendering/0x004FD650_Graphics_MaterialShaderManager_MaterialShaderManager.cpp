#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

namespace Multithreading {
template <class T> class SynchSafePointer {
public:
    T* ptr;
};
}

namespace Graphics {
class MaterialShader;
}

namespace std {
template <class T>
struct vector {
    int pad[4];
    void _Tidy();
    ~vector();
};
}

namespace Graphics {
class MaterialShaderManager : public Graphics::IMemoryFootprint {
public:
    virtual void PurgeReleased();
    virtual ~MaterialShaderManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    std::vector<Multithreading::SynchSafePointer<Graphics::MaterialShader> > vertexShaders;
    std::vector<Multithreading::SynchSafePointer<Graphics::MaterialShader> > pixelShaders;
};
}

// FUNCTION: 0x004FD650
Graphics::MaterialShaderManager::~MaterialShaderManager()
{
}
