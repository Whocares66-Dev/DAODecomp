class CCObject {
public:
    char pad0[0x248];
    int unk248;
    int GetObjectTimer();
};
// FUNCTION: 0x0069A0C0
int CCObject::GetObjectTimer()
{
    return unk248;
}
