namespace D3DDriver {
class D3DResetable {
public:
    char pad0[0x8];
    bool unk8;
    bool IsLost();
};
}
// FUNCTION: 0x00868050
bool D3DDriver::D3DResetable::IsLost()
{
    return unk8;
}
