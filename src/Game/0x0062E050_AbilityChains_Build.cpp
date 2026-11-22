#include <intrin.h>
class GdaStore;

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int GetRowCount();
    virtual int FindColumn(unsigned int id);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual bool GetIntByIndices(int row, int col, int* out);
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

class GuiAbilityRecords;

namespace std {
template<class T> class list {
public:
    int pad[4];
    list();
    ~list() throw();
    void push_back(T const& v);
};
}

namespace Core { template<class T> class ListQueue : public std::list<T> { public: ListQueue(int); }; }
namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class GuiAbilityRecords {
public:
    int pad0[0x68/4];
    SmartData::Attribute unk68;
    static GuiAbilityRecords* Find(unsigned int id);
};

class AbilityTreeNode {
public:
    void DestroyChildren();
};

class AbilityChains {
public:
    static AbilityTreeNode s_skillRoot;
    static AbilityTreeNode s_spellRoot;
    static AbilityTreeNode s_talentRoot;
    static unsigned char s_built;
    void AddNodeRecursive(void* list, int depth);
    static void Build();
};

// FUNCTION: 0x0062E050
void AbilityChains::Build()
{
    if (s_built == 0) {
        C2DASource* table = g_rules->gdaStore->FindTable(1);
        int colA = table->FindColumn(0x66fbc936);
        int colB = table->FindColumn(0xde32796d);
        int colC = table->FindColumn(0xacefc4c2);
        Core::ListQueue<GuiAbilityRecords*> lstSkill(0);
        Core::ListQueue<GuiAbilityRecords*> lstSpell(0);
        Core::ListQueue<GuiAbilityRecords*> lstTalent(0);
        int a = -1;
        int b = -1;
        int c = -1;
        int rows = table->GetRowCount();
        bool ok = true;
        int row = 0;
        if (rows > 0) {
            do {
                if (!ok) break;
                ok = table->GetIntByIndices(row, colA, &a) &&
                    table->GetIntByIndices(row, colB, &b) &&
                    table->GetIntByIndices(row, colC, &c);
                if (ok) {
                    if (a > 0 && c != 0) {
                        GuiAbilityRecords* node = GuiAbilityRecords::Find(a);
                        if (node != 0) {
                            int k = node->unk68.Get();
switch (k) {case 1: lstTalent.push_back(node); break; case 2: lstSpell.push_back(node); break; case 3: lstSkill.push_back(node); break;}
                        }
                    }
                }
next:           ++row;
            } while (row < rows);
        }
        ((AbilityChains*)&s_talentRoot)->AddNodeRecursive(&lstTalent, 1);
        ((AbilityChains*)&s_skillRoot)->AddNodeRecursive(&lstSkill, 1);
        ((AbilityChains*)&s_spellRoot)->AddNodeRecursive(&lstSpell, 1);
        s_built = 1;
    }
}
