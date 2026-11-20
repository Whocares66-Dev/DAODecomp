struct BitFlags
{
    int unk0;
    unsigned flags;
    bool IsSet(unsigned index);
};
// FUNCTION: 0x00423F60
bool BitFlags::IsSet(unsigned index)
{
    return (1 << (index & 0x1f) & flags) != 0;
}
