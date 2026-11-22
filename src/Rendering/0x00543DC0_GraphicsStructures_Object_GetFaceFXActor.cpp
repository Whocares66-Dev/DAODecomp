#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)
#include "FacialAnimation/IFaceAnimatable.h"  // verified class header (tools/adopt.py)
namespace Graphics {


class IBaseObject {
public:
    virtual void vf0();
};
}

namespace Physics {

}

struct Node {
    int pad0[0x68 / 4];
    void* faceFXActor;
};

class Stub {
public:
    Node* GetDword_0x0();
};

namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject, public Physics::ISimulatable, public FacialAnimation::IFaceAnimatable {
public:
    virtual void GetScene();
    virtual void SetScene();
    virtual void* vfAC();
    virtual void vfunction1();
};
}

// FUNCTION: 0x00543DC0
void GraphicsStructures::Object::vfunction1()
{
    Object* obj = this;
    Stub* s = (Stub*)obj->vfAC();
    Node* n = s->GetDword_0x0();
    (void)*(void* volatile*)&n->faceFXActor;
}
