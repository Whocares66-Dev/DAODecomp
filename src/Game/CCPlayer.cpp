#include "CCPlayer.h"
#include "CCParty.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/MessageObserver.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "ResRef.h"
#include "ECBase/ECString.h"
#include "CExoGFF.h"
#include "CClientExoApp.h"

namespace Messages {
class Observer4 {
public:
    virtual void OnNotify(void* message);
    char pad0[0x34];
};
}


class GameObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void* Slot6();
};

class CCreature;

class CCreature {
public:
    virtual void Slot0(int flag);
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0069D2E0
CCCreature* CCPlayer::GetControlledCreature()
{
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(controlledId);
    if (obj != 0) {
        if (obj->Slot6() != 0) {
            return (CCCreature*)((CCreature*)obj->Slot6());
        }
    }
    return (CCCreature*)(0);
}

// From src/Game/0x0069D380_CCPlayer_CCPlayer.cpp
// FUNCTION: 0x0069D380
CCPlayer::~CCPlayer() {
    if (party != 0) {
        delete party;
        party = 0;
    }
}

// From src/Game/0x0069D540_CCPlayer_SetControlled.cpp
// FUNCTION: 0x0069D540
void CCPlayer::SetControlled(void* creature)
{
    CCObject* cur = GetControlledCreature();
    if (creature == 0 || creature == (void*)cur) {
        return;
    }
    CCArea* oldArea = 0;
    CCArea* newArea = 0;
    if (cur != 0 && cur->vf18() != 0) {
        oldArea = cur->Area();
    }
    CCObject* c = (CCObject*)creature;
    controlledId = c->CGameObject_data.Get();
    if (c->vf18() != 0) {
        newArea = c->Area();
    }
    if (cur != 0 && cur->vf18() != 0) {
        cur->UpdateAILevel();
    }
    c->UpdateAILevel();
    if (oldArea != newArea) {
        if (newArea != 0) {
            newArea->SetCurrent(true);
        }
        if (oldArea != 0) {
            oldArea->SetCurrent(false);
        }
    }
}

// From src/Game/0x0069D790_CCPlayer_LoadCreatureFromTemplate.cpp
// FUNCTION: 0x0069D790
unsigned int CCPlayer::LoadCreatureFromTemplate(void* templateName, CCCreature* cr, void* gffStruct, int flag)
{

    CExoGFF* reader = 0;
    unsigned int root;
    if (cr == 0) {
        return 0xf917;
    }
    {
        reader = new CExoGFF(templateName, 0x7eb);
        if (reader != 0) {
            if (reader->unk5C != 0) {

                reader->GetRootStruct(&root);
                int loaded = cr->Load(reader, &root, (Gff4::BlockRef *)(gffStruct), flag);
                if (!loaded) { delete reader; return 0xf917; }
                {
                    delete reader;
                    ResRef* name = (ResRef*)templateName;
                    char* text = name->ToCString();
                    ECBase::ECString tmp(text);
                    cr->wsA = tmp;
                    cr->RestoreState();
                    ECBase::ECString result;
                    void* data = const_cast<wchar_t*>(tmp.c_str());
                    ECBase::ECString::Format(&result, L"(%u)%ls", cr->CGameObject_data.Get(), data);
                    return 0;
                }
            }
            delete reader;
        }
    }
    return 0xf917;
}

// FUNCTION: 0x0069E120
void CCPlayer::ResetForCharGen()
{
    ResetPlayTime();
    CClientExoApp* app = g_clientExoApp;
    unsigned int hero = party->GetHero();
    CCreature* c = (CCreature *)(app->GetCreatureById(hero));
    if (c != 0) {
        c->Slot0(1);
    }
    DestroyParty();
    CreateParty(0xffffffff);
    LoadFromSavegame(0);
}
