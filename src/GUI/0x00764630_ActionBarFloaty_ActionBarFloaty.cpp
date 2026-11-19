// best attempt, score 8 (0 = match), Claude Sonnet: Score 8, 0 bytes differ in the function itself. Trick: defining Floaty::Floaty() throw() {} as __declspec(noinline) in the same TU makes the compiler assume ecx is preserved (no push esi). Remaining: the stand-in Floaty ctor body differs from 0x764550 (8 bytes, unknown members/inits), and ActionBarFloaty scalar deleting dtor name vs Floaty's at 0x764740. Might be fixed by giving Floaty its real members/ctor body, but that cannot be learned from this function.
// Candidate for 0x00764630 ActionBarFloaty::ActionBarFloaty. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Floaty {
public:
    Floaty() throw();
    virtual ~Floaty();
    virtual void Init();
    virtual bool IsKind(int kind) = 0;
    virtual void HasStyle();
    virtual void Update();
    virtual void SetMessage();
    virtual void SetIcon();
    virtual void OnSignalDamage();
};

class ActionBarFloaty : public Floaty {
public:
    ActionBarFloaty();
    virtual void Init();
    virtual bool IsKind(int kind);
    virtual void Update();
};

__declspec(noinline) Floaty::Floaty() throw() { }

// FUNCTION: 0x00764630
ActionBarFloaty::ActionBarFloaty()
    : Floaty()
{
}
