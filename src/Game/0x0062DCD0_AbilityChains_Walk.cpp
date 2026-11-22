extern "C" void _invalid_parameter_noinfo();
// Candidate for 0x0062DCD0 AbilityChains::Walk.
namespace std {
template<class T> class vector {
public:
    void push_back(T const& v);
};
}

void* operator_new(unsigned int size);

class CCCreature {
public:
    bool ForScript_IsHumanoid();
};

class AbilityInstance;
class CCCreatureStats {
public:
    int pad[0x17];
    CCCreature* creature;
    bool HasAbility(unsigned int ability, int abilityType);
    char IsAbilityAvailable(unsigned int ability);
    AbilityInstance* GetAbilityGuiInfo(int ability, int flag);
};

class Ability;
class AbilityInstance;
namespace SmartData {
struct PointerMemberLookup {};
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class Lookup = NoMemberLookup, class Storage = InternalStorage, class Notify = ObserverNotification>
class Attribute {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void Set(T value);
    __declspec(noinline) T Get() { return value; }
    int pad[2];
    T value;
};
}
class AbilityGUIInfo {
public:
    AbilityGUIInfo();
    int pad[0x16];
    SmartData::Attribute<Ability*, SmartData::PointerMemberLookup> a58;
    SmartData::Attribute<int> a68;
    SmartData::Attribute<int> a78;
    SmartData::Attribute<int> a88;
    SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup> a98;
};

class Ability {
public:
    int pad[0x16];
    SmartData::Attribute<int> id;
    int p1[8];
    SmartData::Attribute<int> flags;
    int p2[0x48];
    SmartData::Attribute<int> type;
};

class AbilityTreeNode;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& checked(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return checked(i);
        return s_default;
    }
    static T s_default;
};
}

class AbilityTreeNode {
public:
    ECBase::ECDynArray<AbilityTreeNode*> children;
    int unkC;
    Ability* data;
};

class Stub {
public:
    std::vector<AbilityGUIInfo*>* GetAddress_0xC();
};

class C2DASource {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual bool GetIntByRowId(int row, unsigned col, unsigned* out);
    virtual bool GetBoolByRowId(int row, unsigned col, unsigned char* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

class AbilityChains {
public:
    ECBase::ECDynArray<AbilityTreeNode*> children;
    int unkC;
    Ability* data;
    __forceinline bool AddGui(CCCreatureStats* stats, Stub* chain, int* out, int depth);
    void Walk(CCCreatureStats* stats, Stub* chain, int* out, int depth, unsigned mask);
};

__forceinline bool CanWalkAbility(Ability* d, CCCreatureStats* stats, C2DASource* table, unsigned mask) {
        if ((mask & d->flags.Get()) == 0) {
            return false;
        }
        if (d->type.Get() == 12 && !stats->HasAbility(d->id.Get(), 0)) {
            return false;
        }
        unsigned v = 0;
        if (table != 0) {
            if (table->GetIntByRowId(d->type.Get(), 0xd97c90c5, &v) && (v & 1) && !stats->creature->ForScript_IsHumanoid()) {
                return false;
            }
        }
        unsigned v2 = 0;
        if (table != 0) {
            if (table->GetIntByRowId(d->type.Get(), 0x9bedd4a7, &v2) && v2 != 0 && !stats->HasAbility(v2, 0)) {
                return false;
            }
        }
        unsigned char b = 0;
        if (table != 0) {
            if (table->GetBoolByRowId(d->type.Get(), 0x6ccfcddc, &b) && b != 0 && !stats->HasAbility(d->id.Get(), 0)) {
                return false;
            }
        }
    return true;
}

// FUNCTION: 0x0062DCD0
void AbilityChains::Walk(CCCreatureStats* stats, Stub* chain, int* out, int depth, unsigned mask)
{
    static bool s_justClosed;
    bool hasGui = this->data != 0 && this->data->type.Get() != 12;
    AbilityGUIInfo* gui;
    if (hasGui) gui = new AbilityGUIInfo;
    if (hasGui) {
        AbilityGUIInfo* rec = gui;
        gui->a58.Set(this->data);
        gui->a68.Set(*out);
        gui->a78.Set(depth);
        if (stats->HasAbility(this->data->id.Get(), 0)) {
            gui->a88.Set(1);
        } else if (stats->IsAbilityAvailable(this->data->id.Get())) {
            gui->a88.Set(2);
        } else {
            gui->a88.Set(3);
        }
        chain->GetAddress_0xC()->push_back(rec);
        gui->a98.Set(stats->GetAbilityGuiInfo(this->data->id.Get(), 0));

    }


    unsigned n = this->children.first == 0 ? 0 : (unsigned)(this->children.last - this->children.first);
    s_justClosed = false;
    C2DASource* table = g_rules->gdaStore->FindTable(0x6f);
    for (unsigned i = 0; i < n; ++i) {
        Ability* d = this->children[i]->data;
        if (!CanWalkAbility(d, stats, table, mask)) continue;
        int nd = depth;
        if (hasGui) {
            nd = depth + 1;
        }
        if (s_justClosed) {
            *out += 1;
            s_justClosed = false;
        }
        ((AbilityChains*)this->children[i])->Walk(stats, chain, out, nd, mask);
        s_justClosed = true;
    }
}
