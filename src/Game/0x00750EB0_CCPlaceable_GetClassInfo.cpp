class CCPlaceable {
public:
    int StaticClassInfo();
    int GetClassInfo();
};
// FUNCTION: 0x00750EB0
int CCPlaceable::GetClassInfo()
{
    return StaticClassInfo();
}
