// best attempt, score 8 (0 = match), Claude Sonnet: Function bytes match (0 differ) by defining Floaty::Floaty in same TU as __declspec(noinline) empty body: compiler then knows ecx preserved (no push esi). Score 8 remains from 2 reference problems caused by that stand-in: (1) my Floaty::Floaty body differs from original 0x764550 (8 bytes) - needs real body (members/vftable stores) from that function's own decompile; (2) vftable slot 0 for MessageFloaty is Floaty's scalar deleting destructor at 0x764740, name mismatch; probably needs Floaty ~Floaty defined/declared so MessageFloaty has no own dtor. Siblings IconFloaty/ActionBarFloaty ctors likely same trick.
// Candidate for 0x007645E0 MessageFloaty::MessageFloaty. Check: python tools/daocheck.py <this file>

class Floaty {
public:
    Floaty();
    virtual ~Floaty();
    virtual void Init();
    virtual void IsKind();
    virtual void HasStyle();
    virtual void Update();
    virtual void SetMessage();
    virtual void SetIcon();
    virtual void OnSignalDamage();
};

class MessageFloaty : public Floaty {
public:
    MessageFloaty();
    virtual void Init();
    virtual void IsKind();
    virtual void HasStyle();
    virtual void SetMessage();
};

__declspec(noinline) Floaty::Floaty() { }

// FUNCTION: 0x007645E0
MessageFloaty::MessageFloaty()
{
}
