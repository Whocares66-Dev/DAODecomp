// Candidate for 0x00527A70 Eclipse::IGraphicsInternal::SetWindowSize.

#include "Stub.h"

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

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00527A70
void Eclipse::IGraphicsInternal::SetWindowSize(int width, int height)
{
    this->field50 = width;
    this->field54 = height;
    if (scene58 != 0) {
        if (((Stub*)scene58)->GetDword_0xC0() != 0) {
            Renderer::Renderer* r = (Renderer::Renderer*)((Stub*)scene58)->GetDword_0xC0();
            r->SetWindowRect(0, 0, width, height);
        }
    }
    Console::Console* c = (Console::Console*)Console::Console::Get();
    c->Print(height);
}
