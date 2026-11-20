namespace std {
struct wstring {
    wchar_t buf[8];
    int pad[3];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

class C2DASource {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void GetStringByRowId(unsigned int row, unsigned int stringId, std::wstring* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    char pad0[4];
    GdaStore* gdaStore;  // +0x4
};
extern CRules* g_rules;

class CAppearance {
public:
    char pad0[0x18];
    unsigned char tattoo;  // +0x18

    std::wstring GetTattooMaskFile();
};

// FUNCTION: 0x007486C0
std::wstring CAppearance::GetTattooMaskFile()
{
    if (tattoo) {
        CRules* rules = g_rules;
        GdaStore* store = rules->gdaStore;
        C2DASource* table = store->FindTable(0x51);
        if (table) {
            std::wstring s;
            table->GetStringByRowId(tattoo, 0xe7b466a0, &s);
            return s;
        }
    }
    return std::wstring(L"");
}
