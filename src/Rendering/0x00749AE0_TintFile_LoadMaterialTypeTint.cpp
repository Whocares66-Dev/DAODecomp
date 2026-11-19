// Candidate for 0x00749AE0 TintFile::LoadMaterialTypeTint.

class TintBlock {
public:
    static void __stdcall CopyColors();
};

class TintFile {
public:
    static bool __stdcall LoadFromGdaRowAndMerge(void* out, int row, int tableId, void (__stdcall *mergeFn)());
    static bool __stdcall LoadMaterialTypeTint(void* out, int row);
};

// FUNCTION: 0x00749AE0
bool __stdcall TintFile::LoadMaterialTypeTint(void* out, int row)
{
    if (row == 0) {
        return true;
    }
    return LoadFromGdaRowAndMerge(out, row, 0x59, &TintBlock::CopyColors);
}
