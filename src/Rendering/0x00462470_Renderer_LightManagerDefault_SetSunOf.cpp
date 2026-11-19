namespace Renderer {
class LightState {
public:
    char pad0[0x200];
    float unk200;
    void EaseSun(float t, bool atOnce);
    void SetSun(float* direction, float* colour);
};

class LightManagerDefault {
public:
    char pad0[0x120];
    bool sunOccludable;
    void SetSunOf(void* state, void* subset, float* direction, float* colour, bool atOnce);
};
}

struct SunVec4 {
    float x, y, z, w;
};

// FUNCTION: 0x00462470
void Renderer::LightManagerDefault::SetSunOf(void* state, void* subset, float* direction, float* colour, bool atOnce)
{
    float k = 1.0f;
    if (subset != 0 && sunOccludable && (((int*)subset)[1] == 0 || **(int**)subset != -1)) {
        k = 0.1f;
    }
    Renderer::LightState* s = (Renderer::LightState*)state;
    s->EaseSun(k, atOnce);
    k = s->unk200;
    SunVec4 v;
    v = *(SunVec4*)colour;
    v.x = v.x * k;
    v.y = v.y * k;
    v.z = v.z * k;
    s->SetSun(direction, &v.x);
}
