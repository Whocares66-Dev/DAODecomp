namespace Core {
class Vector {
public:
    int pad[4];
    void VectorClear(unsigned char c);
};
}

namespace Gff4 {
class BlockRef {
public:
    void* a;
    unsigned int b;
    unsigned int c;
    void* GetStructFieldRef(void* outBlockRef, unsigned int fieldId);
    unsigned int GetListCount();
    unsigned int GetListElementDword(int n);
    bool HasField(unsigned int id);
};
}

class CCCreature {
public:
    char pad0[0x7d4];
    unsigned char charType;
};

class CreatureProperties {
public:
    char pad0[0x24];
    void Load(void* saveStruct, bool isHero);
};

class CreatureAbilities {
public:
    void LoadQuickbars(void* saveStruct);
};

class ScriptBackend {
public:
    void ForScript_Engine_SetModalAbilityGUI(unsigned int ability, int a2, int a3);
};

class CCCreatureStats {
public:
    char pad0[0x5c];
    CCCreature* creature;
    char pad1[0xf8 - 0x60];
    Core::Vector activeModalAbilities;
    char pad2[0x190 - 0xf8 - sizeof(Core::Vector)];
    CreatureProperties properties;
    CreatureAbilities* creatureAbilities;

    static unsigned int s_abilityListFieldIds[4];
    static unsigned char s_abilityListEnabled[4];

    void ForScript_Engine_SetModalAbilityGUI(unsigned int id, int status, bool quiet);
    void AddAbility(unsigned int ability, int a2, int a3);
    void LoadFromStruct(Gff4::BlockRef* structure);
};

// FUNCTION: 0x0071EDC0
void CCCreatureStats::LoadFromStruct(Gff4::BlockRef* structure)
{
    properties.Load(structure, creature->charType == 1);
    int i = 1;
    unsigned int* ids = s_abilityListFieldIds;
    int k = 0;
    do {
        if (s_abilityListEnabled[i - 1] != 0) {
            // loop body
            Gff4::BlockRef local;
            structure->GetStructFieldRef(&local, *ids);
            if (local.a != 0) {
                unsigned int j = 0;
                if (local.GetListCount() > 0) {
                    do {
                        AddAbility(local.GetListElementDword(j), i, -1);
                        ++j;
                    } while (j < local.GetListCount());
                }
            }
        }
        ++ids;
        ++i;
        ++k;
    } while (k < 4);

    if (structure->HasField(0x4054)) {
        Gff4::BlockRef local;
        structure->GetStructFieldRef(&local, 0x4054);
        if (local.a != 0) {
            activeModalAbilities.VectorClear(0);
            unsigned int count = local.GetListCount();
            unsigned int j = 0;
            if (count > 0) {
                do {
                    ForScript_Engine_SetModalAbilityGUI(local.GetListElementDword(j), 1, 1);
                    ++j;
                } while (j < count);
            }
        }
    }
    if (creatureAbilities != 0) {
        creatureAbilities->LoadQuickbars(structure);
    }
}

