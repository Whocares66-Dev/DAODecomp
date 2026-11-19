namespace Physics {
class PhysicsScene {
public:
    char pad0[0xac];
    bool unkAC;
    bool IsSimulationEnabled();
};
}
// FUNCTION: 0x0082D7D0
bool Physics::PhysicsScene::IsSimulationEnabled()
{
    return unkAC;
}
