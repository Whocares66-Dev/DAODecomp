struct Core {
    void VectorRemoveValue(void*& value);
};

struct Stub {
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    Core* GetAddress_0xC();
};

class AbilityInstance {
public:
    void ResetAttributes();
    AbilityInstance* FindInList(int abilityId, void* instanceList, void* itemTag);
};

class Destroyer {
public:
    void AddAbilityInstance(AbilityInstance* instance);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0x260];
    Destroyer destroyer;
};

class CreatureAbilities {
public:
    void* GetInstanceList(unsigned int abilityType);
    bool HasQuickslotFor(int abilityId, void* itemTag);
    void RemoveQuickslotsFor(int abilityId, void* itemTag);
    void RemoveAbility(int abilityId, int type, void* tag);
};

// FUNCTION: 0x0062CF60
void CreatureAbilities::RemoveAbility(int abilityId, int type, void* tag)
{
    Stub* list = (Stub*)GetInstanceList(type);
    void* origTag = tag;
    AbilityInstance* inst = ((AbilityInstance*)this)->FindInList(abilityId, list->GetAddress_0xC(), origTag);
    tag = inst;
    if (inst != 0) {
        if (type == 4) {
            if (HasQuickslotFor(abilityId, origTag)) {
                inst->ResetAttributes();
                return;
            }
        }
        RemoveQuickslotsFor(abilityId, origTag);
        list->GetAddress_0xC()->VectorRemoveValue(tag);
        list->vfunc9();
        EclipseGame* game = EclipseGame::Get();
        game->destroyer.AddAbilityInstance(inst);
    }
}
