// Candidate for 0x00528FB0 Eclipse::IGraphicsInternal::RemoveOffscreenScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Core {
class Vector {
public:
    template<class T> void VectorRemoveValue(T& value);
};
}

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00528FB0
void Eclipse::IGraphicsInternal::RemoveOffscreenScene(Graphics::ISceneInstance* scene)
{
    offscreenScenes.RemoveValue(scene);
}
