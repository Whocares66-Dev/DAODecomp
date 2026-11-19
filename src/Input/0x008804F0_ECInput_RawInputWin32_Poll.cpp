namespace ECInput {
class RawInputWin32 {
public:
    void PollKeyboard(int arg);
    void ReadMouse(int arg);
    void RefreshDeviceStates();
    void Poll(int arg);
    char pad0[0x14];
    int mouseX;
    int mouseY;
};
}

// FUNCTION: 0x008804F0
void ECInput::RawInputWin32::Poll(int arg)
{
    mouseX = 0;
    mouseY = 0;
    PollKeyboard(arg);
    ReadMouse(arg);
    RefreshDeviceStates();
}
