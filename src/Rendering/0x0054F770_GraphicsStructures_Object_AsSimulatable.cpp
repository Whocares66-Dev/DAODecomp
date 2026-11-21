#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)
#include "FacialAnimation/IFaceAnimatable.h"  // verified class header (tools/adopt.py)
namespace Physics {

}

namespace Graphics {


class IBaseObject {
public:
    virtual ~IBaseObject();
};
}

namespace FacialAnimation {

}

namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject, public Physics::ISimulatable, public FacialAnimation::IFaceAnimatable {
public:
    void* AsSimulatable();
};
}

// FUNCTION: 0x0054F770
void* GraphicsStructures::Object::AsSimulatable()
{
    if ((char*)this - 8 != 0) {
        return (char*)this + 4;
    }
    return 0;
}
