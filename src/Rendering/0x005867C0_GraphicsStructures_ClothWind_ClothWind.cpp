namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    VectorUA4f();
};
}

__declspec(noinline) Math::VectorUA4f::VectorUA4f()
{
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    w = 0.0f;
}

struct Vector4f { float x,y,z,w; Vector4f() : x(0.0f), y(0.0f), z(0.0f) {} };
namespace GraphicsStructures {
class ClothWind {
public:
    Vector4f direction;
    float channelResponse;
    float channelRateLimit;
    float strength;
    float gustStrengthMin;
    float gustStrengthMax;
    float gustDurationMin;
    float gustDurationMax;
    float gustIntervalMin;
    float gustIntervalMax;
    float gustDirectionChange;
    int pad0[2];
    Vector4f gustAxisRatio;
    bool useWorldWindParameters;
    bool useWorldWindDirection;
    bool scaleStrengthByWorldWind;
    char pad1;
    float worldWindSamplePeriod;
    float worldWindStrength;
    float worldWindTimer;
    float currentStrength;
    float gustStrength;
    float gustTimer;
    bool gusting;
    char pad2[3];
    float gustDirectionOffset[4];
    int channels[0x10];
    void* worldWindSampler;
    void Reset();
    ClothWind();
};
}

__declspec(noinline) void GraphicsStructures::ClothWind::Reset()
{
    currentStrength = 0.0f;
}

// FUNCTION: 0x005867C0
GraphicsStructures::ClothWind::ClothWind()
    : channelResponse(0.0f), channelRateLimit(0.0f), strength(0.0f), gustStrengthMin(0.0f), gustStrengthMax(0.0f), gustDurationMin(0.0f), gustDurationMax(0.0f), gustIntervalMin(0.0f), gustIntervalMax(0.0f), gustDirectionChange(0.0f)
{
    useWorldWindParameters = true;
    useWorldWindDirection = true;
    scaleStrengthByWorldWind = true;
    worldWindSamplePeriod = 1.0f;
    worldWindTimer = 0.0f;
    gustDirectionOffset[0] = 0.0f;
    gustDirectionOffset[1] = 0.0f;
    gustDirectionOffset[2] = 0.0f;
    ((Math::VectorUA4f*)((char*)this + 0x80))->Math::VectorUA4f::VectorUA4f();
    ((Math::VectorUA4f*)((char*)this + 0x90))->Math::VectorUA4f::VectorUA4f();
    ((Math::VectorUA4f*)((char*)this + 0xa0))->Math::VectorUA4f::VectorUA4f();
    ((Math::VectorUA4f*)((char*)this + 0xb0))->Math::VectorUA4f::VectorUA4f();
    worldWindSampler = 0;
    Reset();
}
