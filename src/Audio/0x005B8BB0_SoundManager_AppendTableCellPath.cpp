#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t buf[14];
    wstring();
    ~wstring();
};
}

class PathList {
public:
    void FUN_0054B380(std::wstring* s);
};

class SoundManager {
public:
    char pad0[0x2C];
    float conversationDistanceScale;
    int maxAmbientVoices;

    bool GetStringByRowId(int tableId, int rowId, int columnId, void* outString);  // 0x005B6BA0, this unused
    void AppendTableCellPath(unsigned int table, unsigned int row, unsigned int column, PathList* out_paths);
};

// LTCG: the original loads out_paths after `this` (the whole-program build knew GetStringByRowId leaves this
// unused); per file it is loaded first. The old file reached the order with a fake CRules class whose inline body
// the compiler could see; set aside for the LTCG build instead.
// FUNCTION: 0x005B8BB0
void SoundManager::AppendTableCellPath(unsigned int table, unsigned int row, unsigned int column, PathList* out_paths)
{
    std::wstring s;
    if (GetStringByRowId(table, row, column, &s) == 1) {
        out_paths->FUN_0054B380(&s);
    }
}
