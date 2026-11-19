class TintFile {
public:
    bool LoadFromGdaRow(void* out, unsigned int row, int tableId);
};

class CAppearance {
public:
    int pad0[11];
    unsigned int hairColor;        // +0x2C
    bool LoadHairTint(void* dest);
};

// FUNCTION: 0x00749BC0
bool CAppearance::LoadHairTint(void* dest)
{
    return ((TintFile*)this)->LoadFromGdaRow(dest, hairColor, 0x54);
}
