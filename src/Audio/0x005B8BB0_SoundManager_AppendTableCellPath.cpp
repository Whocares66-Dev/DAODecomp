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

class CRules {
public:
    __declspec(noinline) bool GetStringByRowId(int tableId, int rowId, int columnId, void* outString) { return false; }
};

class SoundManager {
public:
    char pad0[0x2C];
    float conversationDistanceScale;
    int maxAmbientVoices;

    void AppendTableCellPath(unsigned int table, unsigned int row, unsigned int column, PathList* out_paths);
};

// FUNCTION: 0x005B8BB0
void SoundManager::AppendTableCellPath(unsigned int table, unsigned int row, unsigned int column, PathList* out_paths)
{
    std::wstring s;
    if (((CRules*)this)->GetStringByRowId(table, row, column, &s) == 1) {
        out_paths->FUN_0054B380(&s);
    }
}
