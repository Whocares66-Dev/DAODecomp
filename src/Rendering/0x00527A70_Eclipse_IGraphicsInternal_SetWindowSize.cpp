// Candidate for 0x00527A70 Eclipse::IGraphicsInternal::SetWindowSize.

class Stub {
public:
    void* GetDword_0xC0();
};

namespace Renderer {
class Renderer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void SetWindowRect(int a, int b, int width, int height);
};
}

namespace Console {
class Console {
public:
    static void* Get();
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void Print(int value);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0x4C];
    int width;
    int height;
    void* unk58;

    virtual void SetWindowSize(int width, int height);
};
}

// FUNCTION: 0x00527A70
void Eclipse::IGraphicsInternal::SetWindowSize(int width, int height)
{
    this->width = width;
    this->height = height;
    if (unk58 != 0) {
        if (((Stub*)unk58)->GetDword_0xC0() != 0) {
            Renderer::Renderer* r = (Renderer::Renderer*)((Stub*)unk58)->GetDword_0xC0();
            r->SetWindowRect(0, 0, width, height);
        }
    }
    Console::Console* c = (Console::Console*)Console::Console::Get();
    c->Print(height);
}
