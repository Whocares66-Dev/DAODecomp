namespace Physics {
class PhysicsControllerCapsule {
public:
    char pad0[0xd];
    bool unkD;
    bool IsCollidingSides();
};
}
// FUNCTION: 0x00838220
bool Physics::PhysicsControllerCapsule::IsCollidingSides()
{
    return unkD;
}
