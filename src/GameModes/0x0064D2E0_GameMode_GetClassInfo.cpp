class GameMode {
public:
    int StaticClassInfo();
    int GetClassInfo();
};
// FUNCTION: 0x0064D2E0
int GameMode::GetClassInfo()
{
    return StaticClassInfo();
}
