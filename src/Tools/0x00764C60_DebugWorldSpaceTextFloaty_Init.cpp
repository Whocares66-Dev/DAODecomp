class Floaty {
public:
    void Init(bool announce, void* obj, unsigned int id);
    static void __stdcall QueueCreate(int count);
};

class DebugWorldSpaceTextFloaty : public Floaty {
public:
    void Init(bool show, int target, int extra);
};

// FUNCTION: 0x00764C60
void DebugWorldSpaceTextFloaty::Init(bool show, int target, int extra)
{
    Floaty::Init(show, (void*)target, extra);
    if (show) {
        Floaty::QueueCreate(5);
    }
}
