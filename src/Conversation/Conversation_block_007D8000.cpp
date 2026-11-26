#include "EC/Cutscene/Actor/ActionPlayAnimation.h"
#include "Quaternion.h"
#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"
#include "EC/Cutscene/Actor/Action.h"

namespace Gff4 {
float __cdecl ReadFloat(void* base, int fieldOffset);
}

template<> void std::vector<void*>::_Tidy() throw();

namespace Renderer {
class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
};
class FrameBufferResource;
}

class Core {
public:
    template <class T>
    void VectorRemoveValue(T* value);
};

extern Core g_screenFrameBufferEffects;

namespace EC {
namespace Cutscene {
class Actor::ActionFrameBufferEffect : public Actor::Action {
public:
    virtual ~ActionFrameBufferEffect();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    Renderer::FrameBufferEffect* effect;
    Renderer::FrameBufferResource* timeResource;
    unsigned char addedToScreenList;
    std::vector<void*> unk34;
    std::vector<void*> unk44;
};
}
}

// Supply the declaration from Gff4/StructReader.h alongside the partial reader
// declaration in Action.h. Both headers define StructReader.

typedef std::vector<float*> NoiseVector;
template<> NoiseVector::vector(size_type);
template<> void NoiseVector::resize(size_type);
template<> void NoiseVector::_Tidy() throw();

extern float* DAT_00c38e88;
void __cdecl CutsceneShake_MakeNoise(float start, float stop, unsigned int seed, float frequency, int noiseType, bool correlated, float roughness, float rampIn, float rampOut, float** table, unsigned int* count);
namespace EC { namespace Cutscene {
class Actor::ActionShake : public Actor::Action {
public:
    ActionShake(Gff4::StructReader* reader, EC::Cutscene::Actor* actor);
    virtual ~ActionShake(); virtual void Update(float dt, float tLocal);
    unsigned char shakeType; int noiseSeed; float noiseFrequency; unsigned char noiseType; bool noiseCorrelated;
    float noiseRoughness, rampIn, rampOut;
    ECBase::ECDynArray<float*> noiseTables;
    __forceinline float** CurveTable(unsigned int i) {
        if (i < noiseTables.size()) return &noiseTables.RawFirst()[i];
        return &DAT_00c38e88;
    }
};
}}

struct ViewBuffer { int a,b,c,d; };
__forceinline unsigned char ReadByteById(Gff4::StructReader* r, unsigned id, unsigned char value) {
    ViewBuffer buf; void* f = r->GetTemplateView(&buf)->FindFieldById(id);
    return r->ReadByte(f, &value);
}
__forceinline unsigned int ReadDwordById(Gff4::StructReader* r, unsigned id, unsigned value) {
    ViewBuffer buf; void* f = r->GetTemplateView(&buf)->FindFieldById(id);
    return r->ReadDword((unsigned*)f, &value);
}
__forceinline float ReadFloatById(Gff4::StructReader* r, unsigned id, float value) {
    ViewBuffer buf; void* f = r->GetTemplateView(&buf)->FindFieldById(id);
    return r->ReadFloat(f, &value);
}

// From src/Conversation/0x007D9450_EC_Cutscene_Actor_ActionPlayAnimation_AddExtendedGadAtEnd.cpp
// FUNCTION: 0x007D9450
void EC::Cutscene::Actor::ActionPlayAnimation::AddExtendedGadAtEnd(float time)
{
    int positionCount;
    if (unkB4 != 0 && (int)unkB8 != -1) {
        positionCount = *(int*)(unkB4 + unkB8);
    } else {
        positionCount = 0;
    }
    int positionStart = positionCount - 3;
    float z = Gff4::ReadFloat((void* volatile&)unkB4, unkB8 + 4 + (positionStart + 2) * 4);
    float y = Gff4::ReadFloat((void*)unkB4, unkB8 + 4 + (positionStart + 1) * 4);
    AxisVector3 position;
    position.x = Gff4::ReadFloat((void*)unkB4, unkB8 + 4 + positionStart * 4);
    position.y = y;
    position.z = z;

    int rotationCount;
    if (unkBC != 0 && (int)unkC0 != -1) {
        rotationCount = *(int*)(unkBC + unkC0);
    } else {
        rotationCount = 0;
    }
    int rotationStart = rotationCount - 4;
    Quaternion rotation;
    rotation.x = Gff4::ReadFloat((void* volatile&)unkBC, unkC0 + 4 + rotationStart * 4);
    rotation.y = Gff4::ReadFloat((void*)unkBC, unkC0 + 4 + (rotationStart + 1) * 4);
    rotation.z = Gff4::ReadFloat((void*)unkBC, unkC0 + 4 + (rotationStart + 2) * 4);
    rotation.w = Gff4::ReadFloat((void*)unkBC, unkC0 + 4 + (rotationStart + 3) * 4);

    RotateGadDelta(&position);
    float endTime = flag81 ? time : -1.0f;
    actor->AddExtendedGad(endTime, &position.x, &rotation.x, flag83);
}

// From src/Conversation/0x007D96D0_EC_Cutscene_Actor_ActionFrameBufferEffect_ActionFrameBufferEffect.cpp
// FUNCTION: 0x007D96D0
EC::Cutscene::Actor::ActionFrameBufferEffect::~ActionFrameBufferEffect()
{
    void* e = effect;
    g_screenFrameBufferEffects.VectorRemoveValue<void*>(&e);
    if (effect) {
        delete effect;
    }
}

// From src/Conversation/0x007DA990_EC_Cutscene_Actor_ActionShake_ActionShake.cpp
// FUNCTION: 0x007DA990
EC::Cutscene::Actor::ActionShake::ActionShake(Gff4::StructReader* reader, EC::Cutscene::Actor* actor) : Action(reader, actor), noiseTables(0) {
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
    for (;;) {
        unsigned int n = curves.size();
        if (i >= n) break;
        unsigned int count;
        CutsceneShake_MakeNoise(start, stop, noiseSeed, noiseFrequency, noiseType, noiseCorrelated, noiseRoughness, rampIn, rampOut, CurveTable(i), &count);
        for (int j=0; j<(int)count; ++j) {
            float* p = *CurveTable(i) + j;
            *p = EvalCurve(i, (float)j * 0.01f) * *p;
        }
        ++i;
    }
}
