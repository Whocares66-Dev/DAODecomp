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
    void erase(const K& key);
    char pad[0x48];
};
}

namespace SmartData {
template<class T> struct Attribute {
    T Get();
};
}

int GetAbilityType(unsigned int ability, int hint);

struct Core {
    template<class T> void VectorRemoveValue(T value);
};

class CooldownManager {
public:
    void Remove(int ability, void* tag);
};

class CreatureAbilities {
public:
    bool HasQuickslotFor(int abilityId, void* itemTag);
    void RemoveQuickslotsFor(int abilityId, void* itemTag);
    void DetachInstanceCooldown(int abilityId, int type, void* tag);
    void RemoveAbility(int abilityId, int type, void* tag);
};

class CCParty {
public:
    void UpdateSurvival();
    int IsInParty(unsigned int id);
};

class CCCreature {
public:
    int pad0;
    SmartData::Attribute<int> attr4;
    CCParty* GetParty();
    void ApplyAnimationTree(int kind, void* name, char flag);
};

class CRules {
public:
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
};

extern CRules* g_rules;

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
    void RemoveQueuedAbilityCommands(int ability);
    void RemoveAbility(unsigned int ability, int type, std::wstring* tag, int mode);
};

// FUNCTION: 0x0071EF00
void CCCreatureStats::RemoveAbility(unsigned int ability, int type, std::wstring* tag, int mode) {
    // Keep the tag saved while temporary strings and animation trees use ebp.
    std::wstring* volatile tg = tag;
    unsigned int ab = ability;
    int abilityType = GetAbilityType(ab, type);
    if (HasAbility(ab, abilityType)) {
        if (mode != 2) {
            QueueAbilityAcquiredEvent(ab, -1, -1);
            ApplyPassive(ab, appliedStyleCondition, false);
            {
                std::wstring s;
                if (tag) s = *tag;
                Cooldowns()->Remove(ab, &s);
                Core* vec = (Core*)GetAbilityVector(GetAbilityType(ab, abilityType));
                vec->VectorRemoveValue<unsigned int*>(&ability);
                CCCreature* cr = creature;
                unsigned int v = cr->attr4.Get();
                if (cr->GetParty()->IsInParty(v)) {
                    creature->GetParty()->UpdateSurvival();
                }
                unsigned int local4c = 0;
                g_rules->GetInt(1, ab, 0xde32796d, (int*)&local4c);
                std::wstring t;
                g_rules->GetString(0x6f, local4c, 0x70f463fa, &t);
                if (animationTrees.count(t)) {
                    *(int*)&animationTrees[t] -= 1;
                    if (*(int*)&animationTrees[t] == 0) {
                        creature->ApplyAnimationTree(2, &t, 0);
                        animationTrees.erase(t);
                    }
                }
                CreatureAbilities* ca = creatureAbilities;
                if (ca) {
                    if (mode == 1 || (abilityType == 4 && ca->HasQuickslotFor(ab, tg))) {
                        if (mode == 1 && abilityType != 4) ca->RemoveQuickslotsFor(ab, tg);
                        creatureAbilities->DetachInstanceCooldown(ab, abilityType, tg);
                    }
                }
            }
            tag = tg;
        }
        if (mode != 1 && creatureAbilities) {
            creatureAbilities->RemoveAbility(ab, abilityType, tag);
        }
        RemoveQueuedAbilityCommands(ab);
    }
}
