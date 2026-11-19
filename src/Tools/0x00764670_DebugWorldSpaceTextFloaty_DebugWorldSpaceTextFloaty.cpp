namespace std {
class wstring {
public:
    wstring();
    ~wstring();
};
}

class Floaty {
public:
    Floaty();
    virtual ~Floaty() throw();
    virtual void Init(bool show, int target, int extra);
    virtual bool IsKind(int kind) = 0;
    virtual void HasStyle();
    virtual void Update(float dt);
    virtual void SetMessage();
    virtual void SetIcon();
    virtual void OnSignalDamage();
private:
    int pad0[19];
};

struct DebugWorldSpaceTextFloatyData {
    float unk50;
    float unk54;
    float unk58;
    DebugWorldSpaceTextFloatyData() : unk50(0), unk54(0), unk58(0) {}
};

class DebugWorldSpaceTextFloaty : public Floaty {
public:
    DebugWorldSpaceTextFloaty();
    virtual ~DebugWorldSpaceTextFloaty();
    virtual void Init(bool show, int target, int extra);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);
private:
    DebugWorldSpaceTextFloatyData data;
    int pad1;
    std::wstring text;
};

// FUNCTION: 0x00764670
DebugWorldSpaceTextFloaty::DebugWorldSpaceTextFloaty()
{
}
