namespace Physics {
class PhysicsControllerCapsule {
public:
    char pad0[0xe];
    bool unkE;
    bool IsCollidingUp();
};
}
// FUNCTION: 0x00838230
bool Physics::PhysicsControllerCapsule::IsCollidingUp()
{
    return unkE;
}
