namespace Renderer {
extern float g_effectDeltaTime;

struct FloatRamp {
    void Advance(float dt);
};

struct Ramp {
    float duration;
    int pad44[2];
    float elapsed;
    float t;
    bool active;
};

class FBFloat32Resource {
public:
    int pad0[10];
    bool dirty;
    float value;
    int pad30[2];
    int pad38[2];
    Ramp ramp;
    void OnEvent(int event);
};
}

// FUNCTION: 0x0045F4B0
void Renderer::FBFloat32Resource::OnEvent(int event)
{
    if (event == 2 && ramp.active) {
        FloatRamp* r = reinterpret_cast<FloatRamp*>(&pad38[0]);
        r->Advance(g_effectDeltaTime);
    }
}
