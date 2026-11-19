class IRoomLayout {
public:
    char pad0[0x2a8];
    int unk2A8;
    int* GetSceneObjectVector();
};
// FUNCTION: 0x00A285C0
int* IRoomLayout::GetSceneObjectVector()
{
    return &unk2A8;
}
