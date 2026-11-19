namespace Graphics {
class MaterialInternalParamTemp {
public:
    char pad0[0x60];
    int unk60;
    int GetParam();
};
}
// FUNCTION: 0x005097F0
int Graphics::MaterialInternalParamTemp::GetParam()
{
    return unk60;
}
