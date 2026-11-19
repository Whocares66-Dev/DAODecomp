struct Stub {
    static bool ReturnFalse();
};

class CGameEffect {
public:
    char pad0[0x28];
    int durationType;
    int duration;
    char pad1[0x44 - 0x30];
    int abilityId;

    static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId);
    static void __stdcall Prepare(CGameEffect* self, int type, float f, int creatorId, int ability);
};

// FUNCTION: 0x0065C760
void __stdcall CGameEffect::Prepare(CGameEffect* self, int type, float f, int creatorId, int ability)
{
    if (type > 0 && (type <= 4 || type == 6))
        self->durationType = (unsigned char)type;
    else
        self->durationType = 3;
    if (type == 2) {
        int r = (int)((double)f * 1000.0);
        if (r == 0)
            Stub::ReturnFalse();
        self->duration = r;
    }
    SetCreatorFromObjectId(self, creatorId);
    self->abilityId = ability;
}
