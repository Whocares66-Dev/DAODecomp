namespace Physics {
class MeshShapePrototype {
public:
    char pad0[0xfc];
    int unkFC;
    int GetMesh();
};
}
// FUNCTION: 0x0081B2C0
int Physics::MeshShapePrototype::GetMesh()
{
    return unkFC;
}
