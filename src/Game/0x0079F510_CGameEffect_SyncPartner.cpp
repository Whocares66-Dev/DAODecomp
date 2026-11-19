class CDataArrays {
public:
    int GetObject(int index);
};

class CGameEffect {
public:
    char pad0[0x40];
    int creatorId;
    static bool __stdcall IsHolderCreator(CGameEffect* effect);
    static int __stdcall SyncPartner(CGameEffect* effect);
};

// FUNCTION: 0x0079F510
int __stdcall CGameEffect::SyncPartner(CGameEffect* effect)
{
    if (!IsHolderCreator(effect))
        return effect->creatorId;
    return ((CDataArrays*)effect)->GetObject(1);
}
