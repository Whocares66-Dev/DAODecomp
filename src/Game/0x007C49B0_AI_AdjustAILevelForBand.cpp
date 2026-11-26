struct AISubObject {
    void* vptr;
};

struct AICreature {
    void* vptr;
    char pad0[0x6c];
    AISubObject sub70;
};

typedef int (__thiscall *AIVirtFn)(void*);

// FUNCTION: 0x007C49B0
int __cdecl AI_AdjustAILevelForBand(void* creature, int baseLevel)
{
    int level = baseLevel;
    AICreature* c = (AICreature*)creature;
    int r = ((AIVirtFn)(*(void***)c)[0x1d0 / 4])(c);
    if (r == 0) {
        int s = ((AIVirtFn)(*(void***)&c->sub70)[0x64 / 4])(&c->sub70);
        switch (s) {
        case 0:
            level = level + 2;
            break;
        case 2:
            level = level + 1;
            break;
        }
    } else {
        level = level - 1;
    }
    int u = ((level <= 0) - 1) & level;
    if (u >= 4) {
        u = 4;
    }
    return u;
}
