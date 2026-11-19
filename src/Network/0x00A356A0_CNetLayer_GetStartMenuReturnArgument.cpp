class CNetLayer {
public:
    char pad0[0x43220];
    int unk43220;
    int GetStartMenuReturnArgument();
};
// FUNCTION: 0x00A356A0
int CNetLayer::GetStartMenuReturnArgument()
{
    return unk43220;
}
