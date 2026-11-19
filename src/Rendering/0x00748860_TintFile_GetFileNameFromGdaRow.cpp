// Candidate for 0x00748860 TintFile::GetFileNameFromGdaRow.

namespace std {
    class wstring {
    public:
        char raw[0x1c];
        wstring();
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
    virtual void GetStringByRowId(int row, unsigned int key, std::wstring* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct RulesData {
    int unk0;
    GdaStore* gdaStore;
};

struct CRules {
    RulesData CRules_data;
};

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
    GdaStore* store = rules->CRules_data.gdaStore;
    C2DASource* src = store->FindTable(table);
    if (src != 0) {
        src->GetStringByRowId(row, 0xaba37ea1, &result);
    }
    return result;
}
