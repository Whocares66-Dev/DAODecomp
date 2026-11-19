// Candidate for 0x0045FD40 Renderer::FrameBufferEventGroup::RunOwnEvent. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class FrameBufferEventGroup {
public:
    int pad0[8];      // +0x00 .. +0x1C
    int unk20;        // +0x20
    void Run(int event);
    void RunOwnEvent();
};
}

// FUNCTION: 0x0045FD40
void Renderer::FrameBufferEventGroup::RunOwnEvent()
{
    Run(unk20);
}
