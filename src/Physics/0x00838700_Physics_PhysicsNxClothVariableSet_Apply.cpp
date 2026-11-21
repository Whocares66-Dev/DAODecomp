#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

namespace Physics {

template<class T>
class PhysicsNxClothVariableSet {
public:
    PhysicsNxClothVariableSet() { nxCloth = 0; }
    virtual ~PhysicsNxClothVariableSet() {}
    void Apply();
    NxCloth* nxCloth;
    T value;
    int parameter;
};

}

// FUNCTION: 0x00838700
template<> void Physics::PhysicsNxClothVariableSet<float>::Apply()
{
    switch (parameter) {
    case 0:
        nxCloth->setThickness(value);
        return;
    case 1:
        nxCloth->setBendingStiffness(value);
        return;
    case 2:
        nxCloth->setStretchingStiffness(value);
        return;
    case 3:
        nxCloth->setDampingCoefficient(value);
        return;
    case 4:
        nxCloth->setFriction(value);
        return;
    case 5:
        nxCloth->setPressure(value);
        return;
    case 6:
        nxCloth->setTearFactor(value);
        return;
    case 7:
        nxCloth->setCollisionResponseCoefficient(value);
        return;
    case 8:
    case 9:
        nxCloth->setAttachmentResponseCoefficient(value);
        return;
    case 11:
        nxCloth->setSleepLinearVelocity(value);
        return;
    case 12:
    case 13:
    case 14:
        {
            NxVec3 v = nxCloth->getExternalAcceleration();

            switch (parameter) {
            case 12:
                v.x = value;
                break;
            case 13:
                v.y = value;
                break;
            case 14:
                v.z = value;
                break;
            }

            nxCloth->setExternalAcceleration(v);
        }
        return;
    }
}
