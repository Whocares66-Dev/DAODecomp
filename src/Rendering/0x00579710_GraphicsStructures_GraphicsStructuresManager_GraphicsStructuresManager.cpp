#include <windows.h>
#include "Renderer/LightStatePool.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

template<> inline std::vector<int>::~vector()
{
    void (std::vector<int>::*tidy)() = &std::vector<int>::_Tidy;
    (this->*tidy)();
}

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

namespace stdext {
template<class T> class _Hash {
public:
    ~_Hash();
    int pad[0x44 / 4];
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager : public Graphics::IMemoryFootprint {
public:
    virtual ~GraphicsStructuresManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    stdext::_Hash<int> hash;
    std::vector<int> vec48;
    std::vector<int> vec58;
    std::vector<int> vec68;
    std::vector<void*> vec78;
    Multithreading::Mutex mutex88;
    char padA8[8];
    Renderer::LightStatePool lightStatePoolB0;
};
}

// FUNCTION: 0x00579710
GraphicsStructures::GraphicsStructuresManager::~GraphicsStructuresManager()
{
}
