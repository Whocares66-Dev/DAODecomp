// Candidate for 0x0062A8A0 CreatureAbilities::AddInstancesToStats.

struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
struct Attribute {
    char pad[0x1C];
    int Get();
};
}

class AbilityInstance {
public:
    char pad0[0x58];
    SmartData::Attribute a58;
    char pad1[0xb8 - 0x58 - sizeof(SmartData::Attribute)];
    SmartData::Attribute ab8;
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class CCCreatureStats {
public:
    void AddAbility(int a, int b, int c);
};

extern "C" void __cdecl _invalid_parameter_noinfo();
struct DynArr {
    int unk0;
    AbilityInstance** begin;
    AbilityInstance** end;
    __forceinline unsigned int size() const { return begin == 0 ? 0 : end - begin; }
    __forceinline AbilityInstance*& vec_at(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return begin[i]; }
    __forceinline AbilityInstance*& operator[](unsigned int i) { if (i < size()) return vec_at(i); return ECBase::ECDynArray<AbilityInstance*>::s_default; }
};

class CreatureAbilities {
public:
    char pad0[0x40];
    SmartData::Attribute spells;
    SmartData::Attribute talents;
    SmartData::Attribute skills;
    SmartData::Attribute itemAbilities;
    void* GetInstanceList(unsigned int abilityType);
    void AddInstancesToStats(unsigned int abilityType, void* creature);
};

// FUNCTION: 0x0062A8A0
void CreatureAbilities::AddInstancesToStats(unsigned int abilityType, void* creature)
{
    DynArr* arr = (DynArr*)((Stub*)GetInstanceList(abilityType))->GetAddress_0xC();
    unsigned int count = arr->size();
    unsigned int i = 0;
    if (count > 0) {
        do {
            AbilityInstance* inst = (*arr)[i];
            if (inst->a58.Get() != 0 &&
                (abilityType != 4 || inst->ab8.Get() != -1)) {
                int v4 = inst->ab8.Get();
                ((CCCreatureStats*)((SmartData::Attribute*)((char*)creature + 0x7c4))->Get())
                    ->AddAbility(((AbilityInstance*)inst->a58.Get())->a58.Get(), abilityType, v4);
            }
            ++i;
        } while (i < count);
    }
}

