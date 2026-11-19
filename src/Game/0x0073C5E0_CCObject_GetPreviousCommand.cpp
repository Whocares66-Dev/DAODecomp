class CCObject {
public:
    char pad0[0x2c8];
    int unk2C8;
    int GetPreviousCommand();
};
// FUNCTION: 0x0073C5E0
int CCObject::GetPreviousCommand()
{
    return unk2C8;
}
