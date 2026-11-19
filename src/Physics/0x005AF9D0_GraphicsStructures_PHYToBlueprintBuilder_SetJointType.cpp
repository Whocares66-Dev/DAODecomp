namespace Physics {
class CylindricalJointPrototype { public: CylindricalJointPrototype(); char pad0[0xa0]; };
class D6JointPrototype { public: D6JointPrototype(); char pad0[0x1d0]; };
class DistanceJointPrototype { public: DistanceJointPrototype(); char pad0[0xc0]; };
class FixedJointPrototype { public: FixedJointPrototype(); char pad0[0xa0]; };
class PointInPlaneJointPrototype { public: PointInPlaneJointPrototype(); char pad0[0xa0]; };
class PointOnLineJointPrototype { public: PointOnLineJointPrototype(); char pad0[0xa0]; };
class PrismaticJointPrototype { public: PrismaticJointPrototype(); char pad0[0xa0]; };
class PulleyJointPrototype { public: PulleyJointPrototype(); char pad0[0xe0]; };
class RevoluteJointPrototype { public: RevoluteJointPrototype(); char pad0[0xe0]; };
class SphericalJointPrototype { public: SphericalJointPrototype(); char pad0[0x110]; };
}

namespace GraphicsStructures {
class PHYToBlueprintData;
class PHYToBlueprintBuilder {
public:
    void SetJointType(int type);
private:
    char pad0[0x28];
    void* data28;
    int unk2C;
};
}

// FUNCTION: 0x005AF9D0
void GraphicsStructures::PHYToBlueprintBuilder::SetJointType(int type)
{
    unk2C = type;
    switch (type) {
    case 0:
        data28 = new Physics::CylindricalJointPrototype();
        return;
    case 1:
        data28 = new Physics::D6JointPrototype();
        return;
    case 2:
        data28 = new Physics::DistanceJointPrototype();
        return;
    case 3:
        data28 = new Physics::FixedJointPrototype();
        return;
    case 4:
        data28 = new Physics::PointInPlaneJointPrototype();
        return;
    case 5:
        data28 = new Physics::PointOnLineJointPrototype();
        return;
    case 6:
        data28 = new Physics::PrismaticJointPrototype();
        return;
    case 7:
        data28 = new Physics::PulleyJointPrototype();
        return;
    case 8:
        data28 = new Physics::RevoluteJointPrototype();
        return;
    case 9:
        data28 = new Physics::SphericalJointPrototype();
        return;
    default:
        unk2C = -1;
        return;
    }
}
