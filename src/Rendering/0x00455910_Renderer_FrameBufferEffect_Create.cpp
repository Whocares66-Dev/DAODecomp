namespace Renderer {

class FrameBufferEffect {
public:
    FrameBufferEffect(void* name);
    static void* Create(void* name);
private:
    int pad0[10];
    void** stagesFirst;
    void** stagesLast;
    int pad1[23];
};

}

// FUNCTION: 0x00455910
void* Renderer::FrameBufferEffect::Create(void* name) {
    return new FrameBufferEffect(name);
}
