namespace std {
struct wstring {
    wchar_t pad[14];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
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
    virtual void GetStringByRowId(unsigned int row, unsigned int column, std::wstring* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    char pad0[4];
    GdaStore* gdaStore;
};
extern CRules* g_rules;

class CAppearance {
public:
    char pad0[0x10];
    unsigned int bodyTintMask;  // +0x10
    std::wstring GetBodyTintMaskFile();
};

// FUNCTION: 0x00748790
std::wstring CAppearance::GetBodyTintMaskFile()
{
    if (bodyTintMask != 0) {
        CRules* rules = g_rules;
        GdaStore* store = rules->gdaStore;
        C2DASource* t = store->FindTable(0x52);
        if (t) {
            std::wstring s;
            t->GetStringByRowId(bodyTintMask, 0xe7b466a0, &s);
            return s;
        }
    }
    return std::wstring(L"");
}
