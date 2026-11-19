class G2DA {
public:
    char pad0[0x4];
    bool unk4;
    bool IsLoaded();
};
// FUNCTION: 0x004ECF60
bool G2DA::IsLoaded()
{
    return unk4;
}
