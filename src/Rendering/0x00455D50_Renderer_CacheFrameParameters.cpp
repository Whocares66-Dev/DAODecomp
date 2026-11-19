// Candidate for 0x00455D50 Renderer::CacheFrameParameters.

class Camera {
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual float GetFarPlane();
};

class Stub {
public:
    Camera* GetDword_0xC0();
};

class GraphicsDevice {
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08();
    virtual Stub* GetSubobject();
    char pad0[0x3c - 0x08 + 4];
    float frameDeltaTime;   // 0x3C
};

extern GraphicsDevice* g_graphics;
extern float g_sceneFocalPlane;

class Renderer {
public:
    static float g_effectDeltaTime;
    static void CacheFrameParameters();
};

// FUNCTION: 0x00455D50
void Renderer::CacheFrameParameters()
{
    Stub* s = g_graphics->GetSubobject();
    Camera* cam = s->GetDword_0xC0();
    if (cam != 0) {
        g_sceneFocalPlane = cam->GetFarPlane();
        g_effectDeltaTime = g_graphics->frameDeltaTime;
        return;
    }
    g_effectDeltaTime = g_graphics->frameDeltaTime;
}
