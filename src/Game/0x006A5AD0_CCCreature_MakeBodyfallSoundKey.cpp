class CCCreature {
public:
    int pad0[0x930 / 4];
    unsigned int unk930;
    unsigned int unk934;
    int pad1[(0xB6C - 0x938) / 4];
    unsigned char surfaceSoundRow;
    unsigned int GetSurfaceSoundRow();
    bool MakeBodyfallSoundKey(unsigned int *key);
};

__declspec(noinline) unsigned int CCCreature::GetSurfaceSoundRow()
{
    return surfaceSoundRow & 0xf;
}

// FUNCTION: 0x006A5AD0
bool CCCreature::MakeBodyfallSoundKey(unsigned int *key)
{
    key[0] = 1;
    key[1] = unk934;
    key[2] = GetSurfaceSoundRow();
    key[3] = unk930;
    return true;
}
