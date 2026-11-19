namespace EC {
namespace Cutscene {

class CutscenePlayer {
public:
    void* FindActorById(unsigned int id);
    char pad0[4];
    float fps;
    char pad1[0x118 - 8];
    unsigned char field_0x118;
    char pad2[5];
    unsigned char field_0x11e;
};

class LookAt {
public:
    void Enable();
    void SetTurnSpeedMultiplier(float multiplier);
    void SetNeutralOffset(float yaw, float pitch);
    void SetTargetPosition(unsigned char hasTarget, void* position);
    void Apply(float param_1, bool param_2);
};

__declspec(align(16)) struct PosBuf {
    union {
        struct { float x; float y; } v;
        double d;
    };
    float z;
};

union Slot {
    float f;
    unsigned int u;
    unsigned char c;
};

class Actor {
public:
    LookAt* GetLookAt();
    void GetModelPlacement(float* position, float* rotation, float* third, unsigned int resetFirst);
    void RealignOrientation(float time);
    char pad0[0x150];
    CutscenePlayer* player;
    char pad1[0x15e - 0x154];
    unsigned char realignWanted;
    unsigned char realignSkipsToleranceTest;
    char pad2;
    unsigned char realignForced;
    unsigned char movedThisStep;
    char pad3[0x164 - 0x163];
    float field_0x164;

    class Action {
    public:
        virtual ~Action();
        float start;
        char pad0[8];
        Actor* actor;
        bool firstFrame;
        char pad1[0x28 - 0x15];
    };

    class ActionHeadtracking : public Action {
    public:
        virtual void Update(float dt, float tLocal);
    private:
        unsigned int field_0x28;
        float field_0x2C;
        bool field_0x30;
        bool field_0x31;
        float field_0x34;
    };
};
}
}

// FUNCTION: 0x007D0D00
void EC::Cutscene::Actor::ActionHeadtracking::Update(float dt, float tLocal)
{
    EC::Cutscene::LookAt* lookAt = actor->GetLookAt();
    if (lookAt == 0) {
        return;
    }
    EC::Cutscene::Actor* other = (EC::Cutscene::Actor*)actor->player->FindActorById(field_0x28);
    if (other == actor) {
        other = 0;
    }
    EC::Cutscene::Slot slot;
    EC::Cutscene::PosBuf buf;
    slot.c = 0;
    if (firstFrame) {
        lookAt->Enable();
        lookAt->SetTurnSpeedMultiplier(field_0x2C);
        if (other == 0) {
            lookAt->SetNeutralOffset(0.0f, 0.0f);
            lookAt->SetTargetPosition(0, 0);
        }
        if (field_0x30) {
            actor->realignWanted = 1;
            actor->realignSkipsToleranceTest = 1;
            actor->realignForced = 1;
            buf.v.x = start + tLocal;
            actor->RealignOrientation(buf.v.x);
        }
    }
    if (other != 0) {
        if (tLocal >= other->field_0x164 && other->player->field_0x11e != 0) {
            slot.c = 1;
            other->field_0x164 = other->field_0x164 + 1.0;
        }
        buf.v.x = 0.0f;
        buf.v.y = 0.0f;
        buf.z = 0.0f;
        other->GetModelPlacement(&buf.v.x, 0, 0, slot.u);
        lookAt->SetTargetPosition(1, &buf);
    } else {
        lookAt->SetTargetPosition(0, 0);
    }
    slot.f = 1.0f / actor->player->fps;
    buf.d = tLocal;
    while (slot.f + field_0x34 <= buf.d) {
        EC::Cutscene::CutscenePlayer* p = actor->player;
        if (p->field_0x118 != 0 && p->field_0x11e == 0) {
            slot.f = tLocal - field_0x34;
        }
        field_0x34 = field_0x34 + slot.f;
        lookAt->Apply(slot.f, false);
        actor->movedThisStep = 1;
    }
}
