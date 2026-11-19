#include <xmmintrin.h>

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

class CCParty;
class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

namespace EC {
namespace Cutscene {
class Actor {
public:
    class Action {
    public:
        Action(void* reader, void* actor);
        virtual ~Action();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual void Stop();
        virtual void SetPaused();
        virtual void CollectDependencies(void* actorList);
        virtual void vf18();
        virtual void WantsSubsteps();
        virtual void OnBind();
        char pad[0x24];
    };

    class ActionAutoAdjustHeight : public Action {
    public:
        ActionAutoAdjustHeight(void* gffStruct, void* actor);
        virtual void Update(float dt, float tLocal);
        struct Data {
            int field_0x28;
            int pad2C;
            float field_0x30;
            float field_0x34;
            float field_0x38;
            float field_0x3C;
            Data() { field_0x30 = 0.0f; field_0x34 = 0.0f; field_0x38 = 0.0f; }
        };
        Data data;
    };
};
}
}

class CClientExoApp {
public:
    CCParty* GetParty();
    void* GetCreatureById(unsigned int id);
};

class CCParty {
public:
    char pad[0x1e8];
    SmartData::Attribute leader;
};

// FUNCTION: 0x007DD0D0
EC::Cutscene::Actor::ActionAutoAdjustHeight::ActionAutoAdjustHeight(void* gffStruct, void* actor)
    : Action(gffStruct, actor)
{
    if (g_clientExoApp != 0) {
        CCParty* p = g_clientExoApp->GetParty();
        if (p != 0) {
            p = g_clientExoApp->GetParty();
            int id = p->leader.Get();
            void* c = g_clientExoApp->GetCreatureById(id);
            if (c != 0) {
                typedef float (__thiscall *HeightFn)(void*, int);
                float h = ((HeightFn)(*(void***)c)[0x1b0 / 4])(c, 0);
                Vec4 tmp;
                tmp.x = 0.0f;
                tmp.y = 0.0f;
                tmp.z = (float)(h - 1.75);
                *(__m128*)&data.field_0x30 = *(__m128*)&tmp;
            }
        }
    }
}
