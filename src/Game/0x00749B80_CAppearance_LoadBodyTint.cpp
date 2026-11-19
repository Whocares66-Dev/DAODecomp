namespace TintBlock { void CopyColors(); }

class TintFile {
public:
    bool LoadFromGdaRowAndMerge(void* out, int row, int tableId, void (*mergeFn)());
};

class CAppearance : public TintFile {
public:
    char pad0[0x20];
    unsigned int bodyTint;       // +0x20
    bool LoadBodyTint(void* dest);
};

// FUNCTION: 0x00749B80
bool CAppearance::LoadBodyTint(void* dest)
{
    return LoadFromGdaRowAndMerge(dest, bodyTint, 0x58, TintBlock::CopyColors);
}
