namespace TableInterface {
#include "C2DASource.h"
}
#include "CRules.h"  // verified class header (tools/adopt.py)
namespace std {
class string {
public:
    ~string();
    int pad0;
    union { char buf[16]; char* ptr; } data;
    unsigned size_, cap_;
    const char* c_str() const { return cap_ >= 16 ? data.ptr : data.buf; }
};
class wstring {
public:
    wstring();
    ~wstring();
    string FUN_004C3AE0();
    int pad0;
    wchar_t* data;
    char buf[12];
    unsigned size_, cap_;
};
}
extern CRules* g_rules;
class FeslBuffer {
public:
    void FUN_00437540(const char* source);
    char value[0x44];
};
class FeslTextOwner { public: void SetText(const char* s); };
class AchievementSink { public: virtual void vf00(FeslBuffer* list, int count); };
class OnlineFeatures {
public:
    void LoadAchievementDefinitions(void* sink);
    int pad0[0x140/4];
    FeslBuffer definitions[400];
};
// FUNCTION: 0x0047EC00
void OnlineFeatures::LoadAchievementDefinitions(void* sink)
{
    if (sink) {
        TableInterface::C2DASource* table = reinterpret_cast<TableInterface::C2DASource*>(g_rules->gdaStore->FindTable(0x10c));
        if (table) {
            typedef int (__thiscall *RowCount)(TableInterface::C2DASource*);
            int count = reinterpret_cast<RowCount>((*reinterpret_cast<void***>(table))[5])(table);
            if (count > 400) count = 400;
            int i = 0;
            unsigned rowId = -1;
            int okCount = 0;
            std::wstring name;
            std::wstring description;
            if (count > 0) {
            FeslBuffer* row = definitions;
            do {
                if (table->GetIntByIndices(i, 0, (int*)&rowId) &&
                    table->GetStringByRowId(rowId, 0xbb263395, &name) &&
                    table->GetStringByRowId(rowId, 0x781b98a7, &description) &&
                    rowId <= 399 && name.size_ < 32) {
                    row->FUN_00437540(name.FUN_004C3AE0().c_str());
                    ((FeslTextOwner*)row)->SetText(description.FUN_004C3AE0().c_str());
                    ++okCount;
                    ++row;
                }
                ++i;
            } while (i < count);
            }
            ((AchievementSink*)sink)->vf00(definitions, okCount);
        }
    }
}


