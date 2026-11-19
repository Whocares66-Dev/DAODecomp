// Candidate for 0x0045D850 Renderer::FBIRunSemantic::FBIRunSemantic. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class FrameBufferInstruction {
public:
    FrameBufferInstruction() { unk4 = 0; unk8 = 0xb; }
    virtual ~FrameBufferInstruction();
    virtual void Execute() = 0;
    virtual void Refresh();
    unsigned char unk4;
    int unk8;
};

class FBIRunSemantic : public FrameBufferInstruction {
public:
    FBIRunSemantic(void* filter, void* semantic, void* target);
    virtual void Execute();
    void* semantic;
    void* filter;
    void* target;
};
}

// FUNCTION: 0x0045D850
Renderer::FBIRunSemantic::FBIRunSemantic(void* filter, void* semantic, void* target)
{
    if (semantic != 0 && filter != 0) {
        this->filter = filter;
        this->semantic = semantic;
        this->target = target;
        this->unk4 = 1;
    }
}
