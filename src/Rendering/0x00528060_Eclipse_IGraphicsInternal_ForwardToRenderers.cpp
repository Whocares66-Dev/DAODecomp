// Candidate for 0x00528060 Eclipse::IGraphicsInternal::ForwardToRenderers.

namespace Renderer {
class Renderer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void ForwardEvent(void* x);
};
}

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00528060
void Eclipse::IGraphicsInternal::ForwardToRenderers(void* x)
{
    if (renderer != 0)
        renderer->ForwardEvent(x);
    if (overlay60 != 0)
        overlay60->ForwardEvent(x);
}
