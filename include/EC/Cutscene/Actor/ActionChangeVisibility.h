#pragma once
#include "Gff4/StructReader.h"

namespace EC { namespace Cutscene {
class VisibilityProvider {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26();
    virtual bool IsVisible();
};
class Creature {
public:
    char pad0[0x70];
    VisibilityProvider visibility;
};
class Actor {
public:
    Creature* GetMappedCreature();
    void SetVisible(bool visible);
    class Action {
    public:
        Action(void* reader, void* actor);
        virtual ~Action();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual void vf3();
        virtual void SetPaused();
        virtual void CollectDependencies(void* actorList);
        virtual void vf18();
        virtual void WantsSubsteps();
        virtual void OnBind();
        float start;
        float stop;
        unsigned char type;
        unsigned char category;
        unsigned short pad0E;
        Actor* actor;
        bool firstFrame;
        int curves0, curves1, curves2, curves3;
    };
    class ActionChangeVisibility : public Action {
    public:
        ActionChangeVisibility(void* gffStruct, void* actor);
        virtual ~ActionChangeVisibility();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        bool visible;
    };
};
} }
