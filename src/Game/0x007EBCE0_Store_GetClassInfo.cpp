class Store {
public:
    int StaticClassInfo();
    int GetClassInfo();
};
// FUNCTION: 0x007EBCE0
int Store::GetClassInfo()
{
    return StaticClassInfo();
}
