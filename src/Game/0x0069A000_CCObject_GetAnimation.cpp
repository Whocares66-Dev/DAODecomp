class CCObject {
public:
    char pad0[0xe4];
    int unkE4;
    int GetAnimation();
};
// FUNCTION: 0x0069A000
int CCObject::GetAnimation()
{
    return unkE4;
}
