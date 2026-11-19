class CAppearance {
public:
    char pad0[0x14];
    unsigned int originalBodyTintMask;
    unsigned char tattoo;
    int GetSlotMaterialType(unsigned char slot);
    int GetSlotTintOverride(unsigned char slot);
    bool LoadSlotTints(void* record, unsigned int slot);
};

class TintFile {
public:
    static bool __stdcall LoadMaterialTypeTint(void* out, int row);
    static bool __stdcall LoadTintOverride(void* out, int row);
};

// FUNCTION: 0x00749BE0
bool CAppearance::LoadSlotTints(void* record, unsigned int slot)
{
    bool bVar1;
    bool bVar2;
    int iVar3;

    iVar3 = GetSlotMaterialType((unsigned char)slot);
    bVar1 = TintFile::LoadMaterialTypeTint(record, iVar3);
    iVar3 = GetSlotTintOverride((unsigned char)slot);
    bVar2 = TintFile::LoadTintOverride(record, iVar3);
    if (bVar2 && bVar1) {
        return true;
    }
    return false;
}
