class CNetLayer {
public:
    char pad0[0x4324c];
    int unk4324C;
    int GetJoinedSessionInfo();
};
// FUNCTION: 0x00A35750
int CNetLayer::GetJoinedSessionInfo()
{
    return unk4324C;
}
