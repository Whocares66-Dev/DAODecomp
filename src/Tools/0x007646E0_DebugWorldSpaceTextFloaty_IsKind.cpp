// Candidate for 0x007646E0 DebugWorldSpaceTextFloaty::IsKind. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Floaty {
public:
    virtual ~Floaty();
    virtual void Init();
    virtual void IsKind() = 0;
    virtual void HasStyle();
    virtual void Update();
    virtual void SetMessage();
    virtual void SetIcon();
    virtual void OnSignalDamage();
};

class DebugWorldSpaceTextFloaty : public Floaty {
public:
    virtual ~DebugWorldSpaceTextFloaty();
    virtual void Init(bool show, int target, int extra);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);
};

// FUNCTION: 0x007646E0
bool DebugWorldSpaceTextFloaty::IsKind(int kind)
{
    return kind == 6;
}
