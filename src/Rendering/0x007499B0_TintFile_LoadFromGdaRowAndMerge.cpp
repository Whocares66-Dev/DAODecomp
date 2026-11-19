// Candidate for 0x007499B0 TintFile::LoadFromGdaRowAndMerge. Check: python tools/daocheck.py <this file>

namespace std {
    class wstring {
    public:
        char raw[0x1c];
        ~wstring();
    };
}

class TintBlock : public std::wstring {
public:
    char pad[0xa0];
    TintBlock();
};

class TintFile {
public:
    static std::wstring __cdecl GetFileNameFromGdaRow(int row, int table);
    bool Load(TintBlock* block, std::wstring* name);
    bool LoadFromGdaRowAndMerge(void* out, int row, int tableId, void (TintFile::*mergeFn)(void*, TintBlock*));
};

// FUNCTION: 0x007499B0
bool TintFile::LoadFromGdaRowAndMerge(void* out, int row, int tableId, void (TintFile::*mergeFn)(void*, TintBlock*))
{
    std::wstring name = GetFileNameFromGdaRow(row, tableId);
    if (*(int*)(name.raw + 0x14) != 0) {
        TintBlock block;
        if (Load(&block, &name)) {
            if (mergeFn != 0) {
                (this->*mergeFn)(out, &block);
            }
            return true;
        }
    }
    return false;
}
