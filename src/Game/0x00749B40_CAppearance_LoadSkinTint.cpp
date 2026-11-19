namespace TintBlock { void CopySkinColor(); }

class TintFile {
public:
    bool LoadFromGdaRowAndMerge(void* out, int row, int tableId, void (*mergeFn)());
};

class CAppearance : public TintFile {
public:
    char pad0[0x1c];
    int skinTint;
    bool LoadSkinTint(void* dest);
};

// FUNCTION: 0x00749B40
bool CAppearance::LoadSkinTint(void* dest)
{
    bool ok = true;
    if (skinTint > 0) {
        ok = LoadFromGdaRowAndMerge(dest, skinTint, 0x55, TintBlock::CopySkinColor);
    }
    return ok;
}
