namespace Physics {
class PhysicsControllerCapsule {
public:
    char pad0[0xf];
    bool unkF;
    bool GetCollision(int a0);
};
}
// FUNCTION: 0x00837D20
bool Physics::PhysicsControllerCapsule::GetCollision(int a0)
{
    return unkF;
}
