namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[3];
    wchar_t buf[8];
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    bool count(const K& key);
    V& operator[](const K& key);
    char pad[0x48];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void FindOrAppend(T* item);
    T* data;
    int count;
    int capacity;
    int unk0C;
};
}

namespace SmartData {
template<class T> struct Attribute {
    T Get();
};
}

class CCParty {
public:
    void UpdateSurvival();
    int IsInParty(unsigned int id);
};

class CooldownManager {
public:
    void* FindOrCreate(int ability, void* tag);
};

class CreatureAbilities {
public:
    void AddOrUpdateInstance(int abilityId, int type, unsigned int itemId, void* cooldown);
};

class CCCreature {
public:
    int pad0;
    SmartData::Attribute<int> attr4;
    char pad1[0xc58 - 8];
    int loadingC58;
    CCParty* GetParty();
    void ApplyAnimationTree(int kind, void* name, char flag);
};

class CRules {
public:
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

namespace ScriptBackend {
int GetAbilityType(unsigned int ability, int hint);
}

extern CRules* g_rules;
extern CClientExoApp* g_clientExoApp;

class CCCreatureStats {
public:
    char pad0[0x5c];
    CCCreature* creature;
    char pad1[0x108 - 0x60];
    stdext::hash_map<std::wstring, void*> animationTrees;
    char pad2[0x1b4 - 0x108 - 0x48];
    CreatureAbilities* creatureAbilities;
    int appliedStyleCondition;

    void* GetAbilityVector(int abilityType);
    bool HasAbility(unsigned int ability, int abilityType);
    CooldownManager* Cooldowns();
    void ApplyPassive(unsigned int ability, int condition, bool apply);
    void QueueAbilityAcquiredEvent(int ability, int a2, int a3);
    void AddAbility(unsigned int ability, int unused, unsigned int itemId);
};

// FUNCTION: 0x0071EAC0
void CCCreatureStats::AddAbility(unsigned int ability, int unused, unsigned int itemId) {
    unsigned int ab = ability;
    int abilityType = ScriptBackend::GetAbilityType(ab, 0);
    if (abilityType != 0) {
        bool had = HasAbility(ab, abilityType);
        if (had) {
            if (abilityType != 4) return;
            if (itemId == 0xffffffff) return;
        } else {
            int vecType = ScriptBackend::GetAbilityType(ab, abilityType);
            ECBase::ECDynArray<unsigned int>* vec = (ECBase::ECDynArray<unsigned int>*)GetAbilityVector(vecType);
            vec->FindOrAppend(&ability);
            CCCreature* cr = creature;
            unsigned int v = cr->attr4.Get();
            if (cr->GetParty()->IsInParty(v) != 0) {
                creature->GetParty()->UpdateSurvival();
            }
            unsigned int local4c = 0;
            g_rules->GetInt(1, ab, 0xde32796d, (int*)&local4c);
            std::wstring local48;
            g_rules->GetString(0x6f, local4c, 0x70f463fa, &local48);
            if (!animationTrees.count(local48)) {
                creature->ApplyAnimationTree(0, &local48, 0);
            }
            int* piVar = (int*)&animationTrees[local48];
            *piVar = *piVar + 1;
        }
        std::wstring local2c;
        void* item = g_clientExoApp->GetItemById(itemId);
        if (item != 0) {
            local2c = *(std::wstring*)((char*)item + 0xb8);
        }
        void* cooldown = Cooldowns()->FindOrCreate(ab, &local2c);
        if (creatureAbilities != 0) {
            creatureAbilities->AddOrUpdateInstance(ab, abilityType, itemId, cooldown);
        }
        if (!had && creature->loadingC58 == 0) {
            ApplyPassive(ab, appliedStyleCondition, true);
            QueueAbilityAcquiredEvent(ab, 1, itemId);
        }
    }
}
