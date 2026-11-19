class Floaty {
public:
    void Init(bool announce, void* obj, unsigned int id);
    static void __stdcall QueueCreate(int count);
};

class IconFloaty : public Floaty {
public:
    void Init(bool announce, void* obj, unsigned int id);
};

// FUNCTION: 0x00764AB0
void IconFloaty::Init(bool announce, void* obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    if (announce) {
        Floaty::QueueCreate(2);
    }
}
