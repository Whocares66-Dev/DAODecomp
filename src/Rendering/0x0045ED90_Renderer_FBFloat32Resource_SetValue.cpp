namespace Renderer {
struct Ramp {
    float duration;
    int pad44[2];
    float elapsed;
    float t;
    bool active;
    void Stop() { active = false; t = 0.0f; elapsed = 0.0f; duration = 0.0f; }
};
class FBFloat32Resource {
public:
    int pad0[10];
    bool dirty;
    float value;
    int pad30[4];
    Ramp ramp;
    void SetValue(float v);
};
}

// FUNCTION: 0x0045ED90
void Renderer::FBFloat32Resource::SetValue(float v)
{
    value = v;
    ramp.Stop();
    dirty = true;
}
