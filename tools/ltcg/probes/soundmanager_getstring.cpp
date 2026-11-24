// LTCG probe helper: SoundManager::GetStringByRowId (0x005B6BA0) as the exe has it: `this` unused, the rules global,
// GdaStore::FindTable, then slot 8 (+0x20) of the table; ret 0x10. Its address escapes (it has five callers).
#include <windows.h>
namespace std { class wstring { public: wchar_t buf[14]; wstring(); ~wstring(); }; }
class PathList { public: void FUN_0054B380(std::wstring* s); };
class SoundManager {
public:
    char pad0[0x2C];
    float conversationDistanceScale;
    int maxAmbientVoices;
    bool GetStringByRowId(int tableId, int rowId, int columnId, void* outString);
    void AppendTableCellPath(unsigned int table, unsigned int row, unsigned int column, PathList* out_paths);
};
struct C2DASource {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual bool GetStringByRowId(int rowId, int columnId, void* out);
};
struct GdaStore { C2DASource* FindTable(int id); };
struct CRules { void* vt; GdaStore* gdaStore; };
extern CRules* g_rules;

bool SoundManager::GetStringByRowId(int tableId, int rowId, int columnId, void* outString)
{
    C2DASource* table = g_rules->gdaStore->FindTable(tableId);
    if (table && rowId >= 0)
        return table->GetStringByRowId(rowId, columnId, outString);
    return false;
}

typedef bool (SoundManager::*GetFn)(int, int, int, void*);
GetFn volatile g_ltcgEscapeGetString = &SoundManager::GetStringByRowId;
