namespace D3DDriver {
class D3DGraphicsDriver {
public:
    char pad0[0x10c];
    int unk10C;
    int GetMaxAnisotropy();
};
}
// FUNCTION: 0x0086B520
int D3DDriver::D3DGraphicsDriver::GetMaxAnisotropy()
{
    return unk10C;
}
