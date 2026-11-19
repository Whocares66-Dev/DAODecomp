// Candidate for 0x0071CE60 ScriptBackend::ForScript_GetRemainingCooldown. Check: python tools/daocheck.py <this file>

class CooldownManager;

class CCCreatureStats {
public:
    CooldownManager* Cooldowns();
};

class CooldownManager {
public:
    void* Find(unsigned int a, unsigned int b);
};

class Stub {
public:
    float GetFloat_0xC();
};

class ScriptBackend {
public:
    float ForScript_GetRemainingCooldown(unsigned int a, unsigned int b);
};

// FUNCTION: 0x0071CE60
float ScriptBackend::ForScript_GetRemainingCooldown(unsigned int a, unsigned int b)
{
    void* found = ((CCCreatureStats*)this)->Cooldowns()->Find(a, b);
    if (found != 0) {
        return ((Stub*)((char*)found + 0x24))->GetFloat_0xC();
    }
    return 0.0f;
}
