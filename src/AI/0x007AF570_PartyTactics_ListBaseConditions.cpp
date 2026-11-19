// Candidate for 0x007AF570 PartyTactics::ListBaseConditions. Check: python tools/daocheck.py <this file>

namespace std {
template<class T>
class vector {
public:
    void push_back(const T& v);
};
}

class C2DASource {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int GetRowCount();                                   // slot 5 (+0x14)
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual bool GetIntByRowId(int rowId, unsigned int key, int* out);   // slot 10 (+0x28)
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int key, int* out); // slot 18 (+0x48)
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct RulesData {
    int unk0;
    GdaStore* gdaStore;
};

extern RulesData* g_rules;

class PartyTactics {
public:
    static bool __cdecl ListConditions(int conditionBase, int target, void* ids, void* objects);
    static bool __cdecl ListBaseConditions(int target, void* out);
};

// FUNCTION: 0x007AF570
bool __cdecl PartyTactics::ListBaseConditions(int target, void* out)
{
    bool result = false;
    C2DASource* a = g_rules->gdaStore->FindTable(0x8b);
    C2DASource* b = g_rules->gdaStore->FindTable(0x8c);
    if (a != 0 && b != 0) {
        unsigned int baseMask;
        baseMask = 0;
        if (b->GetIntByRowId(target, 0x12a02374, (int*)&baseMask) && baseMask != 0) {
            int count = a->GetRowCount();
            for (int i = 0; i < count; ++i) {
                unsigned int rowId;
                rowId = 0;
                a->GetIntByRowIndex(i, 0x66fbc936, (int*)&rowId);
                int c;
                unsigned int m;
                bool ok1 = a->GetIntByRowId(rowId, 0x2a1af533, &c);
                bool ok2 = a->GetIntByRowId(rowId, 0x77485db5, (int*)&m);
                if ((ok1 & ok2) && c != 0 && (baseMask & m) != 0 &&
                    PartyTactics::ListConditions(rowId, target, 0, 0)) {
                    result = true;
                    if (out == 0) {
                        return true;
                    }
                    ((std::vector<unsigned int>*)out)->push_back(rowId);
                }
            }
        }
    }
    return result;
}
