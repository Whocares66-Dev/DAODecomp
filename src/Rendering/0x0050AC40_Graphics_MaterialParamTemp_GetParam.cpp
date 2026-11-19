namespace Graphics {
class MaterialParamTemp {
public:
    char pad0[0xd4];
    int unkD4;
    int GetParam();
};
}
// FUNCTION: 0x0050AC40
int Graphics::MaterialParamTemp::GetParam()
{
    return unkD4;
}
