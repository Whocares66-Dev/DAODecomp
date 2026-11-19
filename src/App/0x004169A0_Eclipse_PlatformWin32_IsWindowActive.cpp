namespace Eclipse {
class PlatformWin32 {
public:
    char pad0[0x61];
    bool f;
    bool IsWindowActive();
};
}
// FUNCTION: 0x004169A0
bool Eclipse::PlatformWin32::IsWindowActive()
{
    return f;
}
