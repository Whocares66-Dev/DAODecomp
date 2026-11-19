// Candidate for 0x0061FBA0 DateTimeLocalization::ReadColumnForTag.

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(void* other);
};
}

class C2DASource {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual unsigned int GetRowCount();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* outString);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRulesData {
public:
    int pad0;
    GdaStore* gdaStore;
};

class CRules {
public:
    CRulesData CRules_data;
};

extern CRules* g_rules;

class DateTimeLocalization {
public:
    static bool ReadColumnForTag(void* tag, unsigned int columnHash, void* outString);
};

// FUNCTION: 0x0061FBA0
bool __cdecl DateTimeLocalization::ReadColumnForTag(void* tag, unsigned int columnHash, void* outString)
{
    bool found = false;
    GdaStore* store = 0;
    if (g_rules != 0) {
        store = g_rules->CRules_data.gdaStore;
    }
    if (store != 0) {
        C2DASource* table = store->FindTable(0xa2);
        if (table != 0) {
            int count = (int)table->GetRowCount();
            int row = 0;
            if (count > 0) {
                do {
                    {
                        std::wstring s;
                        table->GetStringByRowIndex(row, 0x2496775e, &s);
                        if (((ECBase::ECString*)&s)->operator==(tag)) {
                            table->GetStringByRowIndex(row, columnHash, outString);
                            found = true;
                            break;
                        }
                    }
                    ++row;
                } while (row < count);
            }
        }
    }
    return found;
}
