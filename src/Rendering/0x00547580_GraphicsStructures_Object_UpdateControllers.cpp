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

namespace Physics {
class PhysicsObject {
public:
    virtual ~PhysicsObject();
    virtual void Step(double dt);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) {
        if (i < size()) return first[i];
        return s_default;
    }
    static T s_default;
};
}

namespace GraphicsStructures {
class Object {
public:
    void UpdateControllers(double dt);
private:
    int pad0[0x180 / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
    int pad1[(0x1B0 - 0x188) / 4];
    ECBase::ECDynArray<Physics::PhysicsObject*> physicsObjects;
    int pad2[(0x2A0 - 0x1B8) / 4];
    bool applyAnimationTrees;
};
}

// FUNCTION: 0x00547580
void GraphicsStructures::Object::UpdateControllers(double dt)
{
    for (unsigned int i = 0; i < animationTrees.size(); ++i) {
        Animation::ModelAnimationTree** r = (i < animationTrees.size())
            ? animationTrees.first + i
            : &ECBase::ECDynArray<Animation::ModelAnimationTree*>::s_default;
        (*r)->Advance(dt, applyAnimationTrees);
    }
    for (unsigned int i = 0; i < physicsObjects.size(); ++i) {
        Physics::PhysicsObject** r = (i < physicsObjects.size())
            ? physicsObjects.first + i
            : &ECBase::ECDynArray<Physics::PhysicsObject*>::s_default;
        (*r)->Step(dt);
    }
}
