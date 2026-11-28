// Candidate for 0x005865F0 GraphicsStructures::ClothWind::SampleWorldWind.
#include <xmmintrin.h>
#include "GraphicsStructures/ClothWindChannel.h" // verified class header (tools/adopt.py)

__declspec(align(16)) struct Vector4f
{
    float x, y, z, w;
};

struct Vector3
{
    float x, y, z;
    Vector3() : x(0), y(0), z(0)
    {
    }
    static Vector4f *Normalized(Vector4f *out, const Vector4f *v);
    __forceinline static Vector3 &Zero()
    {
        static Vector3 s_vector;
        return s_vector;
    }
};

struct WindState
{
    virtual void vf00();
    virtual float vf04();
    virtual void vf08(void *out);
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual float *vf28();
};

struct WindSampler
{
    virtual void vf00();
    virtual void Update(void *position);
    virtual WindState *GetState();
};

struct WindSamplerFactory
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual WindSampler *CreateSampler(void *position);
};

struct GfxOwner
{
    char pad0[0x80];
    WindSamplerFactory *windFactory;
};

struct GraphicsDevice
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual GfxOwner *vf24();
};

extern GraphicsDevice *g_graphics;

namespace GraphicsStructures
{

class ClothWind
{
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
    char pad1[0x40 - 0x38];
    __m128 gustAxisRatio;
    bool useWorldWindParameters;
    bool useWorldWindDirection;
    bool scaleStrengthByWorldWind;
    char pad2[0x58 - 0x53];
    float worldWindStrength;
    char pad3[0x60 - 0x5c];
    float currentStrength;
    char pad4[0x70 - 0x64];
    __m128 gustDirectionOffset;
    ClothWindChannel channels[4];
    WindSampler *worldWindSampler;
    void SampleWorldWind(void *position);
};
} // namespace GraphicsStructures

// FUNCTION: 0x005865F0
void GraphicsStructures::ClothWind::SampleWorldWind(void *position)
{
    if (worldWindSampler == 0)
    {
        GfxOwner *owner = g_graphics->vf24();
        WindSamplerFactory *factory = owner->windFactory;
        if (factory == 0)
        {
            return;
        }
        worldWindSampler = factory->CreateSampler(position);
    }
    worldWindSampler->Update(position);
    WindState *state = worldWindSampler->GetState();
    if (state != 0)
    {
        if (useWorldWindParameters)
        {
            float *p = state->vf28();
            channelResponse = p[0];
            channelRateLimit = p[1];
            strength = p[2];
            gustStrengthMin = p[3];
            gustStrengthMax = p[4];
            gustDurationMin = p[5];
            gustDurationMax = p[6];
            gustIntervalMin = p[7];
            gustIntervalMax = p[8];
            gustDirectionChange = p[9];
            *(__m128 *)&gustAxisRatio = *(__m128 *)(p + 12);
        }
        if (useWorldWindDirection)
        {
            Vector4f wind;
            Vector3 &zero = Vector3::Zero();
            wind.x = zero.x;
            wind.y = zero.y;
            wind.z = zero.z;
            worldWindStrength = state->vf04();
            state->vf08(&wind);
            *(__m128 *)&direction = _mm_add_ps(*(__m128 *)&gustDirectionOffset, *(__m128 *)&wind);
            Vector4f out;
            Vector4f *n = Vector3::Normalized(&out, &direction);
            *(__m128 *)&direction = *(__m128 *)n;
            channels[1].target = direction.x;
            channels[2].target = direction.y;
            channels[3].target = direction.z;
        }
        if (scaleStrengthByWorldWind)
        {
            currentStrength = worldWindStrength * strength;
        }
    }
}
