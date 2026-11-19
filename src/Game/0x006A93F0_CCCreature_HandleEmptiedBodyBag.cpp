class CCObject {
public:
    void RemoveInteractiveEffect();
    void SetObjectInteractive(bool interactive);
};

class CCCreature : public CCObject {
public:
    int pad0[0x790 / 4];
    unsigned int bodyBagId;
    bool CanCorpseDecay();
    void SetDecayDelay(int delay);
    void HandleEmptiedBodyBag(bool param);
};

// FUNCTION: 0x006A93F0
void CCCreature::HandleEmptiedBodyBag(bool param)
{
    RemoveInteractiveEffect();
    SetObjectInteractive(false);
    if (param)
    {
        bodyBagId = 0xffffffff;
    }
    if (CanCorpseDecay())
    {
        SetDecayDelay(0);
    }
}
