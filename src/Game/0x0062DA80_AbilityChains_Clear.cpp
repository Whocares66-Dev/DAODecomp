// Candidate for 0x0062DA80 AbilityChains::Clear. Check: python tools/daocheck.py <this file>

class DeletingMap {
public:
    void DeleteAll();
};

class AbilityTreeNode {
public:
    void DestroyChildren();
};

extern DeletingMap g_guiAbilityRecords;

namespace AbilityChains {
    extern AbilityTreeNode s_skillRoot;
    extern AbilityTreeNode s_spellRoot;
    extern AbilityTreeNode s_talentRoot;
    extern unsigned char s_built;
    void Clear();
}

// FUNCTION: 0x0062DA80
void AbilityChains::Clear()
{
    g_guiAbilityRecords.DeleteAll();
    s_skillRoot.DestroyChildren();
    s_spellRoot.DestroyChildren();
    s_talentRoot.DestroyChildren();
    s_built = 0;
}
