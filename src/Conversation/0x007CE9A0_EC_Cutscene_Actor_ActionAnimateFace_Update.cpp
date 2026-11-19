namespace FacialAnimation {
class FacialAnimationManager {
public:
    virtual ~FacialAnimationManager();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool LoadAnimSet(void* p);
    static FacialAnimationManager* __cdecl Get();
};
}

namespace EC {
namespace Cutscene {
class FacialAnimationPlayer {
public:
    virtual ~FacialAnimationPlayer();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual bool Slot6(void* a, void* b, int c, int d, int e);
    virtual void Slot7();
    virtual void Slot8();
    virtual bool Slot9();
    virtual void Slot10();
    virtual void Slot11(void* a, void* b, double t, int d);
};

class CutscenePlayer {
public:
    char pad0[0x94];
    int state;
    char pad1[0x118 - 0x98];
    unsigned char field_0x118;
};

class Actor {
public:
    FacialAnimationPlayer* GetFacialAnimationPlayer();
    char pad0[0x150];
    CutscenePlayer* player;

    class ActionAnimateFace {
    public:
        virtual ~ActionAnimateFace();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual void Stop();
        virtual void SetPaused(bool paused);

        float start;
        float stop;
        unsigned char type;
        unsigned char category;
        Actor* actor;
        char pad0[0x28 - 0x14];
        char blk28[0x3c - 0x28];
        int field_0x3C;
        char blk40[0x44 - 0x40];
        char blk44[0x58 - 0x44];
        int field_0x58;
        char pad5c[4];
        unsigned char field_0x60;
        char pad61[3];
        int field_0x64;
    };
};
}
}

// FUNCTION: 0x007CE9A0
void EC::Cutscene::Actor::ActionAnimateFace::Update(float dt, float tLocal)
{
    if (!(tLocal < 0.001) || !((tLocal - dt) <= 0.0) || actor->player->field_0x118 != 0) {
        EC::Cutscene::CutscenePlayer* p = actor->player;
        if (p->state == 5 && p->field_0x118 != 0 && field_0x3C != 0 && field_0x58 != 0) {
            FacialAnimation::FacialAnimationManager* mgr = FacialAnimation::FacialAnimationManager::Get();
            void* a = &blk28;
            if (mgr->LoadAnimSet(a)) {
                EC::Cutscene::FacialAnimationPlayer* pl = actor->GetFacialAnimationPlayer();
                if (pl != 0) {
                    pl->Slot11(a, &blk44, (double)tLocal, field_0x64);
                }
            }
        }
    } else {
        if (field_0x60 != 0) goto LAB_007ceab1;
        if (field_0x3C != 0 && field_0x58 != 0) {
            FacialAnimation::FacialAnimationManager* mgr = FacialAnimation::FacialAnimationManager::Get();
            void* a = &blk28;
            if (mgr->LoadAnimSet(a)) {
                EC::Cutscene::FacialAnimationPlayer* pl = actor->GetFacialAnimationPlayer();
                if (pl != 0 && pl->Slot6(a, &blk44, 0, field_0x64, 0)) {
                    field_0x60 = 1;
                }
            }
        }
    }
    if (field_0x60 == 0) return;
LAB_007ceab1:
    {
        EC::Cutscene::FacialAnimationPlayer* pl = actor->GetFacialAnimationPlayer();
        if (pl != 0 && pl->Slot9()) {
            field_0x60 = 0;
        }
    }
}
