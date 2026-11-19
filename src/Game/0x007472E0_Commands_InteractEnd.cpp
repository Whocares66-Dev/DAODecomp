class CCCreature {
public:
    int pad0[0x778 / 4];
    int controllerInteractionCount;
    void SetControllerInteractionCount(unsigned char count);
};

class Commands {
public:
    char pad0[0x50];
    int unk50;
    int EndShared(void* command, void* object);
    int InteractEnd(void* command, void* object);
};

// FUNCTION: 0x007472E0
int Commands::InteractEnd(void* command, void* object)
{
    if (object != 0 && command != 0) {
        typedef CCCreature* (__thiscall *GetFn)(void*);
        typedef void (__thiscall *EndFn)(void*);
        CCCreature* c = ((GetFn)(*(void***)object)[4])(object);
        if (c != 0) {
            c->SetControllerInteractionCount(1);
            ((EndFn)(*(void***)c)[0x178 / 4])(c);
        }
    }
    return EndShared(command, object);
}
