class PRCGUIShared {
public:
    int StaticClassInfo();
    int GetClassInfo();
};
// FUNCTION: 0x004B2910
int PRCGUIShared::GetClassInfo()
{
    return StaticClassInfo();
}
