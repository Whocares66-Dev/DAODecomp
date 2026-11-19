class CCObject {
public:
    char pad0[0x23c];
    bool unk23C;
    bool GetShownInRoom();
};
// FUNCTION: 0x006951C0
bool CCObject::GetShownInRoom()
{
    return unk23C;
}
