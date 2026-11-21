#include <xmmintrin.h>

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class TemplateRef {
public:
    int a, b, c, d;
};
class StructReader {
public:
    TemplateView* GetTemplateView(TemplateRef* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
    float ReadFloat(void* field, float* defaultValue);
    void* ReadFloatVector3(void* outVector3, const void* valueRef, const float* defaultValue);
};
}

namespace EC {
namespace Cutscene {
namespace Actor {
class Action {
public:
    Action(void* reader, void* actor);
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused(bool paused);
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual void WantsSubsteps();
    virtual void OnBind();
    float start;
    float stop;
    unsigned char type;
    unsigned char category;
    void* actor;
    bool firstFrame;
    void* curves[4];
};

struct __declspec(align(16)) FogVector {
    union { __m128 value; struct { float x,y,z,w; }; };
    FogVector() { x=0.0f; y=0.0f; z=0.0f; }
};
class ActionSetFog : public Action {
public:
    ActionSetFog(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    unsigned char field_0x28;
    FogVector fog;
    float field_0x40;
    float field_0x44;
    float field_0x48;
};
}
}
}

// FUNCTION: 0x007DCAF0
EC::Cutscene::Actor::ActionSetFog::ActionSetFog(void* gffStruct, void* actor)
    : Action(gffStruct, actor)
{
    __declspec(align(16)) struct Local { Gff4::TemplateRef vec; Gff4::TemplateRef ref; } local;
    __declspec(align(16)) struct Vec3F { float x, y, z, w; } def;
    float d;
    unsigned char flag;
    Gff4::StructReader* reader = (Gff4::StructReader*)gffStruct;
    flag = 0;
    void* field = reader->GetTemplateView(&local.vec)->FindFieldById(0xc60);
    field_0x28 = reader->ReadByte(field, &flag) != 0;
    def.x = 0.0f; def.y = 0.0f; def.z = 0.0f;
    reader->ReadFloatVector3(&local.vec, reader->GetTemplateView(&local.ref)->FindFieldById(0x5801), (float*)&def);
    fog.value = *(__m128*)&local.vec;
    d = 0.0f;
    field = reader->GetTemplateView(&local.ref)->FindFieldById(0x5802);
    field_0x40 = reader->ReadFloat(field, &d);
    d = 0.0f;
    field = reader->GetTemplateView(&local.ref)->FindFieldById(0x5803);
    field_0x44 = reader->ReadFloat(field, &d);
    d = 0.0f;
    field = reader->GetTemplateView(&local.ref)->FindFieldById(0x5804);
    field_0x48 = reader->ReadFloat(field, &d);
}

