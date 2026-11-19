// Candidate for 0x004FE020 Graphics::MaterialShaderManager::MaterialShaderManager.

namespace General {
template <class T> struct SafePointer { int unk0; };
}

namespace ECBase {
template <class T> class ECDynArray {
public:
    ECDynArray(unsigned int count);
    ~ECDynArray();
    char pad0[0x10];
};
}

namespace Multithreading {
struct SynchSafePointer { int unk0; };
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialShaderManager : public IMemoryFootprint {
public:
    MaterialShaderManager();
    virtual void PurgeReleased();
    virtual ~MaterialShaderManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    ECBase::ECDynArray<General::SafePointer<int> > vertexShaders;
    ECBase::ECDynArray<General::SafePointer<int> > pixelShaders;
};
}

// FUNCTION: 0x004FE020
Graphics::MaterialShaderManager::MaterialShaderManager()
    : vertexShaders(0), pixelShaders(0)
{
}
