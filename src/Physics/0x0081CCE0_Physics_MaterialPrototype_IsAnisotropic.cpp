namespace Physics {
class MaterialPrototype {
public:
    char pad0[0x30];
    int unk30;
    int IsAnisotropic();
};
}
// FUNCTION: 0x0081CCE0
int Physics::MaterialPrototype::IsAnisotropic()
{
    return unk30 & 1;
}
