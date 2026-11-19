namespace D3DDriver {
class D3DGraphicsDriver {
public:
    char pad0[0x100];
    int unk100;
    int GetDevice();
};
}
// FUNCTION: 0x0086B500
int D3DDriver::D3DGraphicsDriver::GetDevice()
{
    return unk100;
}
