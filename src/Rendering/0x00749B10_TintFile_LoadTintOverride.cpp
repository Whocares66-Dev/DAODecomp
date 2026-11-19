// Candidate for 0x00749B10 TintFile::LoadTintOverride.

namespace TintBlock {
    void CopyColors();
}

class TintFile {
public:
    static bool __stdcall LoadFromGdaRowAndMerge(void* out, int row, int tableId, void* mergeFn);
    static bool __stdcall LoadTintOverride(void* out, int row);
};

// FUNCTION: 0x00749B10
bool __stdcall TintFile::LoadTintOverride(void* out, int row)
{
    if (row == 0) {
        return true;
    }
    return LoadFromGdaRowAndMerge(out, row, 0x57, (void*)TintBlock::CopyColors);
}
