#include "../../include/EC/Cutscene/Actor/ActionAutoAdjustHeight.h"

class CCParty;

class CClientExoApp;

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
class Attribute {
public:
    int Get();
};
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

// From src/Conversation/0x007D1280_EC_Cutscene_Actor_ActionAutoAdjustHeight_Update.cpp
// FUNCTION: 0x007D1280
void EC::Cutscene::Actor::ActionAutoAdjustHeight::Update(float dt, float tLocal)
{
    Math::Vector4f tmp;
    Math::Vector4f* p = this->actor->GetStageLocalPosition(&tmp);
    Math::Vector4f r;
    _mm_store_ps(&r.x, _mm_add_ps(*(__m128*)&this->data.field_0x30, *(__m128*)p));
    this->actor->SetStagePlace(&r, 0);
}

// From src/Conversation/0x007DD0D0_EC_Cutscene_Actor_ActionAutoAdjustHeight_ActionAutoAdjustHeight.cpp
// FUNCTION: 0x007DD0D0
EC::Cutscene::Actor::ActionAutoAdjustHeight::ActionAutoAdjustHeight(void* gffStruct, void* actor)
    : Action(static_cast<Gff4::StructReader*>(gffStruct), static_cast<Actor*>(actor))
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
                Math::Vector4f tmp;
                tmp.x = 0.0f;
                tmp.y = 0.0f;
                tmp.z = (float)(h - 1.75);
                *(__m128*)&data.field_0x30 = *(__m128*)&tmp;
            }
        }
    }
}
