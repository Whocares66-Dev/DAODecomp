struct ScaleformFlagStorage {
    void FUN_0091FE50(char enabled);
};

// FUNCTION: 0x0091FE50
void ScaleformFlagStorage::FUN_0091FE50(char enabled)
{
    if (enabled)
        *(unsigned short*)((char*)this + 0xC4) |= 4;
    else
        *(unsigned short*)((char*)this + 0xC4) &= 0xFFFB;
}
