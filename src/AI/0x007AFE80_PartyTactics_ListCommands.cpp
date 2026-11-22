// Candidate for 0x007AFE80 PartyTactics::ListCommands. Check: python tools/daocheck.py <this file>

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
    static bool __cdecl ListAbilities(unsigned int creature, int target, int conditionBase, void* out);
    static bool __cdecl ListModalAbilities(unsigned int creature, void* out);
    static bool __cdecl ListItems(int target, std::vector<unsigned int>* out);
    static bool __cdecl ListCommands(unsigned int creature, int target, int conditionBase, void* out);
};

// FUNCTION: 0x007AFE80
bool __cdecl PartyTactics::ListCommands(unsigned int creature, int target, int conditionBase, void* out)
{
    bool local_1d = false;
    C2DASource* a = g_rules->gdaStore->FindTable(0x8d);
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
                int c1;
                unsigned int m;
                int c2;
                int c3;
                bool okAll = a->GetIntByRowId(rowId, 0x2a1af533, &c1);
                okAll = okAll & a->GetIntByRowId(rowId, 0x77485db5, (int*)&m);
                okAll = okAll & a->GetIntByRowId(rowId, 0xacefc4c2, &c2);
                bool ok4 = a->GetIntByRowId(rowId, 0x58d1de43, &c3);
                if ((okAll & ok4) && c1 != 0 && (baseMask & m) != 0) {
                    bool valid = c2 == 0;
                    if (!valid) {
                        bool cVar5;
                        if (c2 == 4) {
                            if (c3 == 0) {
                                cVar5 = ListAbilities(creature, target, conditionBase, 0);
                            } else {
                                cVar5 = ListItems(target, 0);
                            }
                        } else {
                            if (c2 != 2) {
                                continue;
                            }
                            cVar5 = ListModalAbilities(creature, 0);
                        }
                        valid = cVar5;
                    }
                    if (valid) {
                        local_1d = true;
                        if (out == 0) {
                            return true;
                        }
                        ((std::vector<unsigned int>*)out)->push_back(rowId);
                    }
                }
            }
        }
    }
    return local_1d;
}
