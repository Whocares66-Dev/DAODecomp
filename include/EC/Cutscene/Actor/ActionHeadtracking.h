#pragma once
#include "Gff4/TemplateView.h"
namespace Gff4 {
class StructReader {
public:
    void* GetTemplateView(void* out);
    float ReadFloat(void* field, float* defaultValue);
    unsigned int ReadDword(void* field, unsigned int* defaultValue);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}
namespace EC { namespace Cutscene {
class CutscenePlayer {
public:
    void* FindActorById(unsigned int id);
    char pad0[4]; float fps; char pad1[0x118 - 8];
    unsigned char field_0x118; char pad2[5]; unsigned char field_0x11e;
};
class LookAt {
public:
    void Enable();
    void SetTurnSpeedMultiplier(float multiplier);
    void SetNeutralOffset(float yaw, float pitch);
    void SetTargetPosition(unsigned char hasTarget, void* position);
    void Apply(float param_1, bool param_2);
};
class Actor {
public:
    LookAt* GetLookAt();
    void GetModelPlacement(float* position, float* rotation, float* third, unsigned int resetFirst);
    void RealignOrientation(float time);
    char pad0[0x150]; CutscenePlayer* player;
    char pad1[0x15e - 0x154];
    unsigned char realignWanted, realignSkipsToleranceTest; char pad2;
    unsigned char realignForced, movedThisStep; char pad3[0x164 - 0x163];
    float field_0x164;
    class Action {
    public:
        Action(Gff4::StructReader* reader, void* actor);
        virtual ~Action();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual void Stop();
        virtual void SetPaused();
        virtual void CollectDependencies(void* actorList);
        virtual void vf18();
        virtual int WantsSubsteps();
        virtual void OnBind();
        float start; char pad0[8]; Actor* actor; bool firstFrame; char pad1[0x28 - 0x15];
    };
    class ActionHeadtracking : public Action {
    public:
        ActionHeadtracking(Gff4::StructReader* reader, void* actor);
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual int WantsSubsteps();
        unsigned int field_0x28; float field_0x2C; bool field_0x30, field_0x31;
        union { float field_0x34; float unk34; };
    };
};
}}
