namespace Console {
class ConsoleString {
public:
    char pad0[0x28];
    int unk28;
    int* GetColor();
};
}
// FUNCTION: 0x00844A80
int* Console::ConsoleString::GetColor()
{
    return &unk28;
}
