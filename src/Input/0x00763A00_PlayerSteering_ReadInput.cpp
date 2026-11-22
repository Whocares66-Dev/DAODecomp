// Candidate for 0x00763A00 PlayerSteering::ReadInput.

class CCParty {
public:
    char pad0[0x4a8];
    unsigned char runWalk;
};

class CCCreature {
public:
    CCParty* GetParty();
};

#include "EffectsHolder.h"

class CClientExoApp {
public:
    void* GetControlledCreature();
};

extern CClientExoApp* g_clientExoApp;

class Input {
public:
    static Input* Get();
    bool IsDown(int* key);
};

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
}

class PlayerSteering {
public:
    CCCreature* creature;
    int pad4[(0x10 - 4) / 4];
    Math::Vector4f direction;
    float magnitude;
    unsigned char reverse;
    unsigned char changed;
    unsigned char pad26[2];
    float unk28;
    int pad2C;
    float cameraYaw;
    float heading;
    float facing;
    unsigned char unk3C;
    unsigned char unk3D;
    unsigned char cameraTurning;
    unsigned char pad3F;
    Math::Vector4f lastMovePoint;
    unsigned int lastMoveTick;

    PlayerSteering(void* c);
    void ReadInput(float* out, int unused);
};

__forceinline bool KeyDown(const int& key)
{
    return Input::Get()->IsDown((int*)&key);
}

// FUNCTION: 0x00763A00
void PlayerSteering::ReadInput(float* out, int unused)
{
    void* c = g_clientExoApp->GetControlledCreature();
    if (c != 0) {
        EffectsHolder* h = (EffectsHolder*)((char*)c + 0x70);
        if ((h->GetEffectsFlags() & 0x81) != 0) {
            return;
        }
    }
    if (creature->GetParty() == 0) {
        return;
    }
    unsigned char walk = creature->GetParty()->runWalk;

    bool bVar3 = KeyDown(2) || KeyDown(6);
    bool bVar4 = KeyDown(3);
    bool bVar5 = KeyDown(5) || (KeyDown(0x1b) && KeyDown(0xe));
    bool bVar6 = KeyDown(4) || (KeyDown(0x1a) && KeyDown(0xe));

    float local_10 = bVar3 ? (walk ? 1.0f : 0.5f) : 0.0f;
    float local_c = bVar4 ? (walk ? 1.0f : 0.5f) : 0.0f;
    float local_4 = bVar6 ? (walk ? 1.0f : 0.5f) : 0.0f;
    float fVar2 = bVar5 ? (walk ? 1.0f : 0.5f) : 0.0f;
    out[1] = local_10 - local_c;
    out[0] = fVar2 - local_4;
}
