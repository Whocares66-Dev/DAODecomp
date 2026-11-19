namespace std {
template<class T>
struct vector {
    void push_back(T value);
};
}

extern std::vector<void*> g_floatyBatchCreateIDs;
extern std::vector<int*> g_floatyBatchCreateSymbolIDs;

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
    int pad4C;
};

class OffscreenIndicatorFloaty : public Floaty {
public:
    void Init(bool announce, void* obj, unsigned int id);

    int unk50;
    int unk54;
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

__declspec(noinline) void Floaty::QueueCreate(int symbolId)
{
    g_floatyBatchCreateIDs.push_back((void*)&unk14);
    g_floatyBatchCreateSymbolIDs.push_back(&symbolId);
}

// FUNCTION: 0x00764C30
void OffscreenIndicatorFloaty::Init(bool announce, void* obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    unk50 = 0;
    unk54 = 0;
    if (announce) {
        Floaty::QueueCreate(4);
    }
}
