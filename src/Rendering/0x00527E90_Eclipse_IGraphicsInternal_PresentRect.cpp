namespace Renderer {
class PresentTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6(void* a, void* b, void* c, void* d, void* e);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0x5C];
    Renderer::PresentTarget* presentTarget;

    void PresentRect(void* a, void* b, void* c, void* d, void* e);
};
}

// FUNCTION: 0x00527E90
void Eclipse::IGraphicsInternal::PresentRect(void* a, void* b, void* c, void* d, void* e)
{
    presentTarget->Slot6(a, b, c, d, e);
}
