class Journal {
public:
    int StaticClassInfo();
    int GetClassInfo();
};
// FUNCTION: 0x006F6B30
int Journal::GetClassInfo()
{
    return StaticClassInfo();
}
