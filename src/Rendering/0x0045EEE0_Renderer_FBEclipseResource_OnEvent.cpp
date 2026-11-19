// Candidate for 0x0045EEE0 Renderer::FBEclipseResource::OnEvent.

struct Vec3i {
    int x;
    int y;
    int z;
};

class GraphicsDriver {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual Vec3i vf18();
};

class Graphics {
public:
    int pad0[0xf];
    float f3c;
    static void* __cdecl GetCurrentDriver();
};

extern Graphics* g_graphics;
extern float g_sceneFocalPlane;

namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(void* name, int kind);
    virtual void SetAttribute() = 0;
    virtual void IsValid() = 0;
    virtual void OnEvent(int event);
    virtual ~FrameBufferResource();
    virtual void BlendFrom();
    int kind;          // +0x4
    int exposeMode;    // +0x8
    int unk0C[7];      // +0xC
    unsigned char dirty;     // +0x28
    unsigned char exposed;   // +0x29
    unsigned char animatable;// +0x2A
};

class FBEclipseResource : public FrameBufferResource {
public:
    FBEclipseResource(void* name);
    virtual void SetAttribute();
    virtual void IsValid();
    virtual void OnEvent(int event);
    int engineValue;   // +0x2C
    float value;       // +0x30
    int pad34[2];      // +0x34
    unsigned char held;// +0x3C
};
}

// FUNCTION: 0x0045EEE0
void Renderer::FBEclipseResource::OnEvent(int event)
{
    if (held) {
        return;
    }
    if (event == 2) {
        int e = engineValue;
        if (e == 0) {
            Vec3i r;
            GraphicsDriver* d = (GraphicsDriver*)Graphics::GetCurrentDriver();
            r = d->vf18();
            value = (float)(unsigned)r.x;
            return;
        }
        if (e == 1) {
            Vec3i r;
            GraphicsDriver* d = (GraphicsDriver*)Graphics::GetCurrentDriver();
            r = d->vf18();
            value = (float)(unsigned)r.y;
            return;
        }
        if (e == 2) {
            value = g_graphics->f3c + value;
            return;
        }
        if (e == 3) {
            value = g_sceneFocalPlane;
            return;
        }
        return;
    }
    if (event == 0) {
        if (engineValue == 2) {
            value = 0.0f;
        }
        int e = engineValue;
        if (e == 0) {
            Vec3i r;
            GraphicsDriver* d = (GraphicsDriver*)Graphics::GetCurrentDriver();
            r = d->vf18();
            value = (float)(unsigned)r.x;
            return;
        }
        if (e == 1) {
            Vec3i r;
            GraphicsDriver* d = (GraphicsDriver*)Graphics::GetCurrentDriver();
            r = d->vf18();
            value = (float)(unsigned)r.y;
            return;
        }
        return;
    }
    if (event == 4) {
        if (engineValue == 2) {
            value = 0.0f;
        }
    }
}
