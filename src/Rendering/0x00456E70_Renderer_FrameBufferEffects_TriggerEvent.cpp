namespace Renderer {

class FrameBufferEffects {
public:
    int unk0;
    void* first;
    void* last;
    unsigned char enabled;

    void SendEvent(void* arg);
    static void TriggerEvent(int event);
};

class ICameraInternal {
public:
    void ApplyViewport();
};

void* __cdecl ResolveCamera(void* node);

}

class Stub {
public:
    int GetDword_0xC0();
};

class Graphics {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual int vf24();
};

extern Graphics* g_graphics;
extern Renderer::FrameBufferEffects g_loadedFrameBufferEffects;
extern Renderer::FrameBufferEffects* g_currentFrameBufferEffects;
extern Renderer::FrameBufferEffects g_screenFrameBufferEffects;

// FUNCTION: 0x00456E70
void Renderer::FrameBufferEffects::TriggerEvent(int event)
{
    if (event == 2 && g_graphics != 0) {
        Stub* s = (Stub*)g_graphics->vf24();
        if (s != 0) {
            int node = s->GetDword_0xC0();
            Renderer::ICameraInternal* cam = (Renderer::ICameraInternal*)Renderer::ResolveCamera((void*)node);
            if (cam != 0) {
                cam->ApplyViewport();
            }
        }
    }
    g_loadedFrameBufferEffects.SendEvent((void*)event);
    if (g_currentFrameBufferEffects != 0) {
        g_currentFrameBufferEffects->SendEvent((void*)event);
    }
    g_screenFrameBufferEffects.SendEvent((void*)event);
}
