namespace GUI {
class GUISystem {
public:
    char pad0[0xdc];
    int unkDC;
    int GetSelectionBox();
};
}
// FUNCTION: 0x00524650
int GUI::GUISystem::GetSelectionBox()
{
    return unkDC;
}
