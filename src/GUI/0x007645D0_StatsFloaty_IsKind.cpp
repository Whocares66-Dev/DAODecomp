// Candidate for 0x007645D0 StatsFloaty::IsKind. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Floaty {
public:
    virtual ~Floaty();
    virtual void Init();
    virtual bool IsKind(int kind) = 0;
    virtual void HasStyle();
    virtual void Update();
    virtual void SetMessage();
    virtual void SetIcon();
    virtual void OnSignalDamage();
};

class StatsFloaty : public Floaty {
public:
    virtual void Init();
    virtual bool IsKind(int kind);
    virtual void Update();
};

// FUNCTION: 0x007645D0
bool StatsFloaty::IsKind(int kind)
{
    return kind == 1;
}
