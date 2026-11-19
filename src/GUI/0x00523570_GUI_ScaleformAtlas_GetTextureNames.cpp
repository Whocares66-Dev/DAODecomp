namespace GUI {
class ScaleformAtlas {
public:
    char pad0[0x58];
    int unk58;
    int* GetTextureNames();
};
}
// FUNCTION: 0x00523570
int* GUI::ScaleformAtlas::GetTextureNames()
{
    return &unk58;
}
