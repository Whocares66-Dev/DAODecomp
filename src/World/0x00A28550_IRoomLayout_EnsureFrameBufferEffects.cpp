namespace Renderer {
class FrameBufferEffects {
public:
    FrameBufferEffects(unsigned int reserve);
    int pad0[5];
};
}

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual bool IsLoaded();
    virtual void EnsureFrameBufferEffects();
    int pad0[0x25C / 4];
    Renderer::FrameBufferEffects* frameBufferEffects;
};

// FUNCTION: 0x00A28550
void IRoomLayout::EnsureFrameBufferEffects()
{
    if (frameBufferEffects == 0) {
        frameBufferEffects = new Renderer::FrameBufferEffects(3);
    }
}
