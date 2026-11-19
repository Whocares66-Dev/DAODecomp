#include <math.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

namespace Math {
class Vector4f {
public:
    static float __cdecl Distance(void* a, void* b);
};
}

class CScriptEvent {
public:
    CScriptEvent();
    char pad0[0x20];
    int unk20;
    char pad1[0x50 - 0x24];
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class ClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};
extern ClientExoApp* g_clientExoApp;

struct Holder {
    int pad[2];
    int value;
};

class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute attr;     // 0x004
    char pad1[0x120 - 5];
    float position[4];             // 0x120
    char pad2[0x2B8 - 0x130];
    Holder* unk2B8;                // 0x2B8
    char pad3[0xCD0 - 0x2BC];
    float roamCenter[3];           // 0xCD0
    char pad4[4];
    float roamDistance;            // 0xCE0
    bool roamReturnPending;        // 0xCE4
    char pad5[3];
    int roamCheckTimer;            // 0xCE8

    void CheckRoamDistance();
};

// FUNCTION: 0x006A2D30
void CCCreature::CheckRoamDistance()
{
    if (roamDistance != 0.0f)
    {
        if (roamCheckTimer > 2000)
        {
            float d = Math::Vector4f::Distance(roamCenter, position);
            float a = fabsf(d);
            if (a > roamDistance)
            {
                if (!roamReturnPending)
                {
                    CScriptEvent* ev = new CScriptEvent();
                    ev->unk20 = 0x61;
                    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, attr.Get(), attr.Get(), 10, (int)ev);
                    roamReturnPending = true;
                }
            }
            else
            {
                roamReturnPending = false;
            }
            roamCheckTimer = 0;
        }
        roamCheckTimer = roamCheckTimer + unk2B8->value;
    }
}
