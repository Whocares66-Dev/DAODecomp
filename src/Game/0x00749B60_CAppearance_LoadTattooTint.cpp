namespace TintBlock { void CopyOtherColors(); }

class TintFile {
public:
    bool LoadFromGdaRowAndMerge(void* out, int row, int tableId, void (*mergeFn)());
};

class CAppearance : public TintFile {
public:
    char pad0[0x28];
    unsigned int tattooTint;
    bool LoadTattooTint(void* dest);
};

// FUNCTION: 0x00749B60
bool CAppearance::LoadTattooTint(void* dest)
{
    return LoadFromGdaRowAndMerge(dest, tattooTint, 0x56, TintBlock::CopyOtherColors);
}
