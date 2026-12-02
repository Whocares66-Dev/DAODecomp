#include "EC/Cutscene/Actor/ActionShake.h"
#include "Conversation.h"
#include "Gff4/TemplateView.h"
#include <xmmintrin.h>

typedef std::vector<float *> NoiseVector;
template <> NoiseVector::vector(size_type);
template <> void NoiseVector::resize(size_type);
template __declspec(noinline) void NoiseVector::_Tidy();

void __cdecl CutsceneShake_MakeNoise(float start, float stop, unsigned int seed, float frequency, int noiseType,
                                     bool correlated, float roughness, float rampIn, float rampOut, float **table,
                                     unsigned int *count);

static __forceinline unsigned char ReadByteById(Gff4::StructReader *r, unsigned id, unsigned char value)
{
    Gff4::TemplateView buf;
    void *f = r->GetTemplateView(&buf)->FindFieldById(id);
    return r->ReadByte(f, &value);
}
static __forceinline unsigned int ReadDwordById(Gff4::StructReader *r, unsigned id, unsigned value)
{
    Gff4::TemplateView buf;
    void *f = r->GetTemplateView(&buf)->FindFieldById(id);
    return r->ReadDword((unsigned *)f, &value);
}
static __forceinline float ReadFloatById(Gff4::StructReader *r, unsigned id, float value)
{
    Gff4::TemplateView buf;
    void *f = r->GetTemplateView(&buf)->FindFieldById(id);
    return r->ReadFloat(f, &value);
}
static __forceinline void AddOffset(Math::Vector4f *dst, __m128 deltaVal)
{
    dst->v = _mm_add_ps(deltaVal, dst->v);
}

static __forceinline void Sample(Math::Vector4f &delta, float *const &yaw, float *const &pitch, float *const &roll,
                                 int idx)
{
    delta.x = yaw[idx];
    delta.y = pitch[idx];
    delta.z = roll[idx];
}

// FUNCTION: 0x007D0ED0
void EC::Cutscene::Actor::ActionShake::Update(float dt, float tLocal)
{
    float span = stop - start;
    if (tLocal <= span)
    {
        if (shakeType == 1 || shakeType == 2)
        {
            Math::Vector4f delta;
            delta.x = 0.0f;
            delta.y = 0.0f;
            delta.z = 0.0f;
            if (noiseTables.size() >= 3)
            {
                int idx = (int)(tLocal / 0.009999999776482582);
                Sample(delta, noiseTables[0], noiseTables[1], noiseTables[2], idx);
                Quaternion t1;
                Quaternion t2;
                Quaternion t3;
                if (shakeType == 1)
                {
                    actor->SetStageLocalOrientation(
                        *Quaternion::Multiply(&t3, *(Quaternion *)actor->GetStageLocalOrientation((float *)&t2),
                                              *Quaternion::FromYawPitchRoll(&t1, delta.x, delta.y, delta.z)),
                        0);
                    EC::Cutscene::Actor *a = actor;
                    CutscenePlayer *pl = a->player;
                    Conversation *conv = pl->conversation;
                    if (conv != 0 && pl->cameraActor == a)
                    {
                        AddOffset((Math::Vector4f *)&conv->cameraTurnOffset, delta.v);
                    }
                }
                else if (shakeType == 2)
                {
                    Math::Vector4f *pos = (Math::Vector4f *)actor->GetStageLocalPosition((float *)&t3);
                    *(__m128 *)&t1 = _mm_add_ps(pos->v, delta.v);
                    actor->SetStagePlace((const Math::Vector4f *)&t1, 0);
                }
            }
        }
    }
}

// From
// src/Conversation/0x007D9270_EC_Cutscene_Actor_ActionShake_ActionShake.cpp
// FUNCTION: 0x007D9270
EC::Cutscene::Actor::ActionShake::~ActionShake()
{
    noiseTables.DeleteAll(false);
}

// FUNCTION: 0x007DA990
EC::Cutscene::Actor::ActionShake::ActionShake(Gff4::StructReader *reader, EC::Cutscene::Actor *actor)
    : Action(reader, actor), noiseTables(0)
{
    shakeType = ReadByteById(reader, 0x15e0, 0);
    noiseSeed = ReadDwordById(reader, 0x15e3, 0);
    noiseFrequency = ReadFloatById(reader, 0x15e4, 0.0f);
    noiseType = ReadByteById(reader, 0x15e5, 0);
    noiseCorrelated = ReadByteById(reader, 0x15e6, 0) != 0;
    noiseRoughness = ReadFloatById(reader, 0x15e7, 0.0f);
    rampIn = ReadFloatById(reader, 0x15e8, 0.0f);
    rampOut = ReadFloatById(reader, 0x15e9, 0.0f);
    noiseTables.resize(curves.size());
    unsigned int i = 0;
    for (;;)
    {
        unsigned int n = curves.size();
        if (i >= n)
            break;
        unsigned int count;
        CutsceneShake_MakeNoise(start, stop, noiseSeed, noiseFrequency, noiseType, noiseCorrelated, noiseRoughness,
                                rampIn, rampOut, CurveTable(i), &count);
        for (int j = 0; j < (int)count; ++j)
        {
            float *p = *CurveTable(i) + j;
            *p = EvalCurve(i, (float)j * 0.01f) * *p;
        }
        ++i;
    }
}
