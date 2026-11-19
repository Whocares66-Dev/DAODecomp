namespace std {
class wstring {
public:
    ~wstring();
};
}

class Floaty {
public:
    virtual ~Floaty() throw();
    virtual void Init();
    virtual void IsKind() = 0;
    virtual void HasStyle();
    virtual void Update();
    virtual void SetMessage();
    virtual void SetIcon();
    virtual void OnSignalDamage();
private:
    int pad0[23];
};

class __declspec(novtable) DebugWorldSpaceTextFloaty : public Floaty {
public:
    virtual ~DebugWorldSpaceTextFloaty();
    virtual void Init(bool show, int target, int extra);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);
private:
    std::wstring text;
};

// FUNCTION: 0x007646F0
DebugWorldSpaceTextFloaty::~DebugWorldSpaceTextFloaty()
{
}
