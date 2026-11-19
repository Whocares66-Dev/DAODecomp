class CCCreatureStats {
public:
    int GetRacialType();
    int GetClass();
    int GetBackground();
};

class ScriptBackend {
public:
    static int __fastcall ForScript_GetBackgroundDefaultsIndex(CCCreatureStats* stats);
};

// FUNCTION: 0x0071BE90
int __fastcall ScriptBackend::ForScript_GetBackgroundDefaultsIndex(CCCreatureStats* stats)
{
    int racial = stats->GetRacialType() * 10;
    int cls = stats->GetClass();
    int total = (cls + racial) * 100;
    return stats->GetBackground() + total;
}
