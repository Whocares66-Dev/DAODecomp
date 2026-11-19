// Candidate for 0x00844BC0 Console::ConsoleString::Update.

namespace Console {
class ConsoleString {
public:
    virtual ~ConsoleString();
    virtual bool Update(float dt);
    virtual void vf08();
    virtual void* GetColor();
    virtual void vf10();
    virtual void vf14();
    virtual void SetText(void* text);
    int pad0[5];
    int unk18;
    int unk1C;
    float unk20;
    void UpdateColor();
};
}

// FUNCTION: 0x00844BC0
bool Console::ConsoleString::Update(float dt)
{
    unk20 = unk20 - dt;
    if (unk18 == 0) {
        return false;
    }
    UpdateColor();
    if (unk20 < 0.0f) {
        return false;
    }
    return true;
}
