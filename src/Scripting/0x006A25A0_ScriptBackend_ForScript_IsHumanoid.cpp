// Candidate for 0x006A25A0 ScriptBackend::ForScript_IsHumanoid.

class CAppearance {
public:
    static bool IsCombatHumanoid(unsigned int aprRow);
};

class CScriptTarget {
public:
    int pad0[0x58 / 4];
    unsigned short unk58;
};

class ScriptBackend {
public:
    int pad0[0x7b0 / 4];
    CScriptTarget* target;
    bool ForScript_IsHumanoid();
};

// FUNCTION: 0x006A25A0
bool ScriptBackend::ForScript_IsHumanoid()
{
    bool bVar1 = false;
    if (target != 0) {
        unsigned short row = target->unk58;
        bVar1 = CAppearance::IsCombatHumanoid((unsigned int)row);
    }
    return bVar1;
}
