namespace std {
template<class T> class vector {
public:
    unsigned int size();
    int pad0;
    T* first;
    T* last;
    int pad1;
};

class wstring {
public:
    wstring();
    ~wstring();
    wchar_t buf[8];
    int pad[3];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class CooldownManager {
public:
    void* Find(int ability, void* tag);
};

class CreatureAbilities {
public:
    CreatureAbilities();
    void AddOrUpdateInstance(unsigned int abilityId, int type, unsigned int itemId, void* cooldown);
    char pad[0x1b4];
};

class CCCreature {
public:
    char pad0[0x7d4];
    unsigned char charType;
};

class CreatureProperties {
public:
    void LoadHeroicDefinitions(bool isHero);
    char pad[0x24];
};

class CCCreatureStats {
public:
    void EnsureCreatureAbilities();
    void RegisterCreatureAbilitiesAttributes();
    CooldownManager* Cooldowns();
    char pad0[0x5c];
    CCCreature* creature;
    char pad1[0x150 - 0x60];
    std::vector<unsigned int> talents[4];
    CreatureProperties properties;
    CreatureAbilities* creatureAbilities;
};

extern "C" void __cdecl _invalid_parameter_noinfo();
__forceinline unsigned int InlineSize(std::vector<unsigned int>* v) {
    return v->first == 0 ? 0 : (unsigned int)(v->last - v->first);
}
__forceinline unsigned int* CheckedElem(std::vector<unsigned int>* v, unsigned j) {
    if (!(j < InlineSize(v))) _invalid_parameter_noinfo();
    return v->first+j;
}
__forceinline unsigned int* ElemOrDefault(std::vector<unsigned int>* v, unsigned j) {
    if (j < InlineSize(v)) return CheckedElem(v, j);
    return &ECBase::ECDynArray<unsigned int>::s_default;
}

// FUNCTION: 0x0071CCD0
void CCCreatureStats::EnsureCreatureAbilities() {
    if (creatureAbilities == 0) {
        creatureAbilities = new CreatureAbilities();
        RegisterCreatureAbilitiesAttributes();
        unsigned int i = 0;
        std::vector<unsigned int>* v = talents;
        do {
            unsigned int j = 0;
            if (0 < v->size()) {
                do {
                    std::wstring s;
                    unsigned int* pa = ElemOrDefault(v, j);
                    const unsigned int& ab = *pa;
                    void* cd = Cooldowns()->Find(ab, &s);
                    const unsigned int& ability = *ElemOrDefault(v, j);
                    unsigned int type = i + 1;
                    creatureAbilities->AddOrUpdateInstance(ability, type, 0, cd);
                    } while (++j < v->size());
            }
            ++i;
            ++v;
        } while (i < 4);
        properties.LoadHeroicDefinitions(creature->charType == 1);
    }
}
