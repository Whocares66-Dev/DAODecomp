#include "Gff4/StructReader.h"
// Supply the declaration from Gff4/StructReader.h alongside the partial reader
// declaration in Action.h. Both headers define StructReader.
#include "EC/Cutscene/Actor/Action.h"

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
