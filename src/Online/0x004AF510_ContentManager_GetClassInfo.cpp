class ContentManager {
public:
    int StaticClassInfo();
    int GetClassInfo();
};
// FUNCTION: 0x004AF510
int ContentManager::GetClassInfo()
{
    return StaticClassInfo();
}
