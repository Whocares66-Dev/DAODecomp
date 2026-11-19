// Candidate for 0x00764550 Floaty::Floaty.

struct FloatyVec {
    FloatyVec() : x(0.0f), y(0.0f), z(0.0f) {}
    float x;
    float y;
    float z;
};

class Floaty {
public:
    Floaty();
    virtual ~Floaty();
    virtual void Init();
    virtual void IsKind() = 0;
    virtual void HasStyle();
    virtual void Update();
    virtual void SetMessage();
    virtual void SetIcon();
    virtual void OnSignalDamage();

    int pad0[9];
    int unk28;
    int unk2C;
    FloatyVec vec30;
};

// FUNCTION: 0x00764550
Floaty::Floaty() : unk28(0)
{
}
