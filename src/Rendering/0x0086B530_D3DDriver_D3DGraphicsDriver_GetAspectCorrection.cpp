namespace D3DDriver {
class D3DGraphicsDriver {
public:
    char pad0[0x7368];
    float unk7368;
    float GetAspectCorrection();
};
}
// FUNCTION: 0x0086B530
float D3DDriver::D3DGraphicsDriver::GetAspectCorrection()
{
    return unk7368;
}
