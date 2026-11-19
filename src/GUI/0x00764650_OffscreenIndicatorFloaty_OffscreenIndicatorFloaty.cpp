// best attempt, score 8 (0 = match), Claude Sonnet: Score 8, function itself 0 bytes differ. Trick: define Floaty::Floaty() in same TU as __declspec(noinline) empty body so compiler knows ecx preserved (no push esi). Remaining: my stand-in Floaty ctor differs from real 0x764550 by 8 bytes (real stores Floaty vftable + members; unknown), and vftable slot0 name: derived scalar deleting dtor should be named Floaty::scalar deleting destructor (derived must not generate its own; maybe define Floaty::~Floaty virtual in TU).
// Candidate for 0x00764650 OffscreenIndicatorFloaty::OffscreenIndicatorFloaty. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Floaty {
public:
    Floaty();
    virtual ~Floaty();
    virtual void Init();
    virtual bool IsKind(int kind) = 0;
    virtual void HasStyle();
    virtual void Update();
    virtual void SetMessage();
    virtual void SetIcon();
    virtual void OnSignalDamage();
};

class OffscreenIndicatorFloaty : public Floaty {
public:
    OffscreenIndicatorFloaty();
    virtual void Init();
    virtual bool IsKind(int kind);
    virtual void Update();
    virtual void OnSignalDamage();
};

__declspec(noinline) Floaty::Floaty() { }

// FUNCTION: 0x00764650
OffscreenIndicatorFloaty::OffscreenIndicatorFloaty() : Floaty()
{
}
