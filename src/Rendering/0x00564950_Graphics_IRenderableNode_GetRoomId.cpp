#include "Graphics/IRenderableNode.h"
// Candidate for 0x00564950 Graphics::IRenderableNode::GetRoomId.

namespace Graphics {


// Primary-base view used for the thunk: slot 16 is at +0x40.
class RenderableOwner {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual int s16();
};
}

// FUNCTION: 0x00564950
int Graphics::IRenderableNode::GetRoomId()
{
    return ((RenderableOwner*)((char*)this - 0x180))->s16();
}
