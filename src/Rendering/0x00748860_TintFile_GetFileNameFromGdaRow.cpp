// Candidate for 0x00748860 TintFile::GetFileNameFromGdaRow.

#include "CRules.h"  // verified class header (tools/adopt.py)
namespace std {
    class wstring {
    public:
        char raw[0x1c];
        wstring();
        ~wstring();
    };
}



extern CRules* g_rules;

class TintFile {
public:
    static std::wstring __cdecl GetFileNameFromGdaRow(int row, int table);
};

// FUNCTION: 0x00748860
std::wstring __cdecl TintFile::GetFileNameFromGdaRow(int row, int table)
{
    std::wstring result;
    CRules* rules = g_rules;
    GdaStore* store = rules->gdaStore;
    C2DASource* src = store->FindTable(table);
    if (src != 0) {
        src->GetStringByRowId(row, 0xaba37ea1, &result);
    }
    return result;
}
