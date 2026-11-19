class CreatureAbilities {
public:
    void* FindInstance(int abilityId, void* itemTag);
};

class AbilityGuiInfo {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void SetGuiValue(int value);
};

class CreatureAbilityInstance {
public:
    char pad0[0x68];
    AbilityGuiInfo guiInfo;
};

class CCCreatureStats {
public:
    char pad0[0x5c];
    void* creature;
    char pad1[0x1b4 - 0x60];
    CreatureAbilities* creatureAbilities;
    void SetAbilityGuiAttribute(int ability, int value);
};

// FUNCTION: 0x00719A40
void CCCreatureStats::SetAbilityGuiAttribute(int ability, int value) {
    CreatureAbilities* abilities = creatureAbilities;
    if (abilities) {
        CreatureAbilityInstance* inst = (CreatureAbilityInstance*)abilities->FindInstance(ability, 0);
        if (inst) {
            inst->guiInfo.SetGuiValue(value);
        }
    }
}
