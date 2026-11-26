#include "GraphicsStructures/PHYLoader.h"
#include "Multithreading/SynchSafePointer.h"
#include "Resources.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {
class PHYLoaderPart {
public:
    virtual ~PHYLoaderPart() {}
};
}

extern int DAT_00af046c;

inline Resources::~Resources() { Release(); }

using GraphicsStructures::PHYLoader;


// From src/Physics/0x0058B9A0_GraphicsStructures_PHYLoader_PHYLoader.cpp
namespace GraphicsStructures {
// FUNCTION: 0x0058B9A0
PHYLoader::~PHYLoader() {
    if (part) {
        delete part;
        part = 0;
    }
}
}

// From src/Physics/0x0058BD60_GraphicsStructures_PHYLoader_PHYLoader.cpp
// FUNCTION: 0x0058BD60
GraphicsStructures::PHYLoader::PHYLoader(Multithreading::SynchSafePointer<int> safePointer)
    : part(0), sync(safePointer)
{
}

// From src/Physics/0x0058BF00_GraphicsStructures_PHYLoader_LoadFromResource.cpp
// FUNCTION: 0x0058BF00
bool PHYLoader::LoadFromResource(const void* name, int unused)
{
    Resources res = Resources::Find(const_cast<void*>(name), DAT_00af046c);
    if (res.resource != 0) {
        return LoadPHY(res.Data(), res.Size(), unused);
    }
    return false;
}
