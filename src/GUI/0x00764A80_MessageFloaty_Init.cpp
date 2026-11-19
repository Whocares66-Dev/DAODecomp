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

class MessageFloaty : public Floaty {
public:
    void Init(bool announce, void* obj, unsigned int id);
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

// FUNCTION: 0x00764A80
void MessageFloaty::Init(bool announce, void* obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    unk1C = 4.0f;
    if (announce) {
        QueueCreate(1);
    }
}
