// Candidate for 0x0068CD80 GameModeDialog::GetReplyIconLabel. Check: python tools/daocheck.py <this file>

#include "CRules.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    wstring& operator=(const wstring& other);
    ~wstring();
};
}







extern CRules* g_rules;
extern wchar_t DAT_00AEC7B4[];

class LocString {
public:
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
    LocString(unsigned int stringId);
    void* GetText();
};

std::wstring FUN_004C35F0(const wchar_t* a, const std::wstring& b);

class GameModeDialog {
public:
    std::wstring GetReplyIconLabel(int icon);
};

// FUNCTION: 0x0068CD80
std::wstring GameModeDialog::GetReplyIconLabel(int icon)
{
    int buf[1];

    C2DASource* table = g_rules->gdaStore->FindTable(0xca);
    if (table == 0) {
        return std::wstring(L"???");
    }
    std::wstring label;
    buf[0] = 0;
    table->GetIntByRowId(icon, 0x406341be, &buf[0]);
    if (buf[0] != 0) {
        label = *(std::wstring*)LocString(buf[0]).GetText();
    } else {
        table->GetStringByRowId(icon, 0xb22d0123, &label);
        label = FUN_004C35F0(DAT_00AEC7B4, label);
    }
    return label;
}



