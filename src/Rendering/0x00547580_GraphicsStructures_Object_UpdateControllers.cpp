#include "Physics/PhysicsObject.h"  // verified class header (tools/adopt.py)
namespace Animation {
class ModelAnimationTree {
public:
    virtual ~ModelAnimationTree();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void Advance(double dt, bool apply);
};
}

namespace GraphicsStructures {
class Controller {
public:
    virtual ~Controller();
    virtual void Step(double dt);
};

class Object {
public:
    void UpdateControllers(double dt);
private:
    int pad0[(0x180 - offsetof(ECBase::ECDynArray<Animation::ModelAnimationTree*>, _Myfirst)) / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
    int pad1[(0x1B0 - 0x180 - sizeof(ECBase::ECDynArray<Animation::ModelAnimationTree*>)) / 4];
    ECBase::ECDynArray<Controller*> controllers;
    int pad2[(0x2A0 - 0x1B0 - sizeof(ECBase::ECDynArray<Controller*>) + offsetof(ECBase::ECDynArray<Controller*>, _Myfirst)) / 4];
    bool applyAnimationTrees;
};
}

// FUNCTION: 0x00547580
void GraphicsStructures::Object::UpdateControllers(double dt)
{
    for (unsigned int i = 0; i < animationTrees.size(); ++i) {
        Animation::ModelAnimationTree** r = (i < animationTrees.size())
            ? animationTrees._Myfirst + i
            : &ECBase::ECDynArray<Animation::ModelAnimationTree*>::s_default;
        (*r)->Advance(dt, applyAnimationTrees);
    }
    for (unsigned int i = 0; i < controllers.size(); ++i) {
        Controller** r = (i < controllers.size())
            ? controllers._Myfirst + i
            : &ECBase::ECDynArray<Controller*>::s_default;
        (*r)->Step(dt);
    }
}
