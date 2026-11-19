namespace D3DDriver {
class D3DGraphicsDriver {
public:
    char pad0[0x735c];
    bool unk735C;
    bool IsInScene();
};
}
// FUNCTION: 0x008687A0
bool D3DDriver::D3DGraphicsDriver::IsInScene()
{
    return unk735C;
}
