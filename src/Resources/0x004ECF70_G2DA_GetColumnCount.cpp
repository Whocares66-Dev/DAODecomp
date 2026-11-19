class G2DA {
public:
    char pad0[0x2c];
    int unk2C;
    int GetColumnCount();
};
// FUNCTION: 0x004ECF70
int G2DA::GetColumnCount()
{
    return unk2C;
}
