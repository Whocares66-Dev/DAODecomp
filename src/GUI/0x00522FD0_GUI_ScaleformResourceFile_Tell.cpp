namespace GUI {
class ScaleformResourceFile {
public:
    char pad0[0x30];
    int x;
    int y;
    int Tell();
};
}
// FUNCTION: 0x00522FD0
int GUI::ScaleformResourceFile::Tell()
{
    return y - x;
}
