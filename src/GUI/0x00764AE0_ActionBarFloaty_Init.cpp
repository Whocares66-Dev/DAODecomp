class Floaty {
public:
    void Init(bool announce, void* obj, unsigned int id);
    void QueueCreate(int symbolId);

    int pad0[4];
    void* unk10;
    unsigned int unk14;
    bool unk18;
    float unk1C;
    bool unk20;
    bool unk21;
    bool unk22;
    int unk24;
    int pad28[6];
    int unk40;
    int unk44;
    int unk48;
};

class ActionBarFloaty : public Floaty {
public:
    void Init(bool announce, void* obj, unsigned int id);

    int pad4C[1];
    float unk50;
    bool unk54;
};

__declspec(noinline) void Floaty::Init(bool announce, void* obj, unsigned int id)
{
    unk1C = -1.0f;
    unk10 = obj;
    unk14 = id;
    unk18 = false;
    unk20 = false;
    unk21 = false;
    unk22 = false;
    unk24 = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
}

// FUNCTION: 0x00764AE0
void ActionBarFloaty::Init(bool announce, void* obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    unk50 = -1.0f;
    unk54 = false;
    if (announce) {
        QueueCreate(3);
    }
}
