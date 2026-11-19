class CCParty {
public:
    int StaticClassInfo();
    int GetClassInfo();
};
// FUNCTION: 0x00639D30
int CCParty::GetClassInfo()
{
    return StaticClassInfo();
}
