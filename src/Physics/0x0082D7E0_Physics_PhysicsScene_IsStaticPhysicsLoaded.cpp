namespace Physics {
class PhysicsScene {
public:
    char pad0[0x18b];
    bool unk18B;
    bool IsStaticPhysicsLoaded();
};
}
// FUNCTION: 0x0082D7E0
bool Physics::PhysicsScene::IsStaticPhysicsLoaded()
{
    return unk18B;
}
