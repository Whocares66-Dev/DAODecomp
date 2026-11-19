class IGUISystem {
public:
    int StaticClassIdPtr();
    int GetClassInfo();
};
// FUNCTION: 0x00401E10
int IGUISystem::GetClassInfo()
{
    return StaticClassIdPtr();
}
