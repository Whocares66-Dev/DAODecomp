namespace D3DDriver {
class D3DUmbraRenderer {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void FlushLines();
};

class D3DGraphicsDriver {
public:
    int pad0[0x736c / 4];
    D3DUmbraRenderer* umbraRenderer;
    void FlushUmbraLines();
};
}

// FUNCTION: 0x00869D70
void D3DDriver::D3DGraphicsDriver::FlushUmbraLines()
{
    if (umbraRenderer != 0)
        umbraRenderer->FlushLines();
}
