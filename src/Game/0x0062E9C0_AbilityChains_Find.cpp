class CreatureAbilities;

class CCCreatureStats {
public:
    char pad0[0x1b4];
    CreatureAbilities* creatureAbilities;
};

class AbilityTreeNode {
public:
    void DestroyChildren();
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};
}

class unk_ptr;

class Stub {
public:
    void* GetAddress_0xC();
};

class ChainBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
};

class AbilityChains {
public:
    static AbilityTreeNode s_skillRoot;
    static AbilityTreeNode s_spellRoot;
    static AbilityTreeNode s_talentRoot;
    void Walk(CCCreatureStats* s, void* chain, CCCreatureStats** out, int zero, int b);
    static void Build();
    static void Find(CCCreatureStats* stats, int kind, int b);
};

// FUNCTION: 0x0062E9C0
void AbilityChains::Find(CCCreatureStats* stats, int kind, int b)
{
    CreatureAbilities* abil = stats->creatureAbilities;
    if (abil == 0) {
        return;
    }
    Build();
    char* chain;
    void* root;
    switch (kind) {
    case 1:
        root = &s_talentRoot;
        chain = (char*)abil + 0xb0;
        break;
    case 2:
        root = &s_spellRoot;
        chain = (char*)abil + 0xcc;
        break;
    case 3:
        root = &s_skillRoot;
        chain = (char*)abil + 0xe8;
        break;
    default:
        return;
    }
    ((ECBase::ECDynArray<unk_ptr>*)((Stub*)chain)->GetAddress_0xC())->DestroyAll(0);
    CCCreatureStats* out = 0;
    ((AbilityChains*)root)->Walk(stats, chain, &out, 0, b);
    ((ChainBase*)chain)->vf24();
}
