namespace Physics {
class PhysicsScene {
public:
    char pad0[0x18a];
    bool unk18A;
    bool GetPromoteStaticToKinematic();
};
}
// FUNCTION: 0x00821050
bool Physics::PhysicsScene::GetPromoteStaticToKinematic()
{
    return unk18A;
}
