class CRoom {
public:
    char pad0[0x320];
    int unk320;
    int GetIndex();
};
// FUNCTION: 0x005D33D0
int CRoom::GetIndex()
{
    return unk320;
}
