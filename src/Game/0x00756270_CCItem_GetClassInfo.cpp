class CCItem {
public:
    int StaticClassInfo();
    int GetClassInfo();
};
// FUNCTION: 0x00756270
int CCItem::GetClassInfo()
{
    return StaticClassInfo();
}
