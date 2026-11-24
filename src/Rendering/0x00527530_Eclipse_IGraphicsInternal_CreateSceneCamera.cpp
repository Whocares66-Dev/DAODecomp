#include "ECBase/ECString.h"
// Candidate for 0x00527530 Eclipse::IGraphicsInternal::CreateSceneCamera.

#include "GraphicsStructures/SceneCamera.h"  // verified class header (tools/adopt.py)

namespace Eclipse {
class IGraphicsInternal {
public:
    void* CreateSceneCamera(void* name);
};
}

// FUNCTION: 0x00527530
void* Eclipse::IGraphicsInternal::CreateSceneCamera(void* name)
{
    return new GraphicsStructures::SceneCamera(static_cast<const ECBase::ECString*>(name), false, 0);
}
