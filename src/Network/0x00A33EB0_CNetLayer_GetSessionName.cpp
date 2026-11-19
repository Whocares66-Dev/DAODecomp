class CNetLayer {
public:
    char pad0[0x43118];
    int unk43118;
    int* GetSessionName();
};
// FUNCTION: 0x00A33EB0
int* CNetLayer::GetSessionName()
{
    return &unk43118;
}
