class CGameEffect {
public:
    virtual ~CGameEffect();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual int GetId();
    char pad0[0x3c];
    int creatorId;
    bool IsHolderCreator(CGameEffect* effect);
};

// FUNCTION: 0x0079F4F0
bool CGameEffect::IsHolderCreator(CGameEffect* effect)
{
    int c = effect->creatorId;
    return c == GetId();
}
