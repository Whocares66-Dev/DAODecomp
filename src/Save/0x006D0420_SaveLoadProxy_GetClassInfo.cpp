class SaveLoadProxy {
public:
    int StaticClassInfo();
    int GetClassInfo();
};
// FUNCTION: 0x006D0420
int SaveLoadProxy::GetClassInfo()
{
    return StaticClassInfo();
}
