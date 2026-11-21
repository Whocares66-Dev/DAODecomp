// Candidate for 0x0068CD80 GameModeDialog::GetReplyIconLabel. Check: python tools/daocheck.py <this file>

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

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void GetStringByRowId(int rowId, unsigned int key, std::wstring* out);
    virtual void vf24();
    virtual void GetIntByRowId(int rowId, unsigned int key, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
};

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



