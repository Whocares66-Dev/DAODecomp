// Candidate for 0x004FE020 Graphics::MaterialShaderManager::MaterialShaderManager.

#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"
namespace General {
template <class T> struct SafePointer { int unk0; };
}


namespace Graphics {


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
