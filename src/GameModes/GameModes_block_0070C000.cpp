#include "GameModeController.h"
#include "CClientExoApp.h"
#include <GameModeExplore.h>
#include "SmartData/Attribute.h"
#include "CCParty.h"
#include "Stub.h"

class CameraControllerExplore {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void SnapToTarget();
};

class CCObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(); virtual void vfF4(); virtual void vfF8(); virtual void vfFC();
    virtual void vf100(); virtual void vf104(); virtual void vf108(); virtual void vf10C();
    virtual void vf110(); virtual void vf114(); virtual void vf118(); virtual void vf11C();
    virtual void vf120(); virtual void vf124(); virtual void vf128(); virtual void vf12C();
    virtual void vf130(); virtual void vf134(); virtual void vf138(); virtual void vf13C();
    virtual void vf140(); virtual void vf144(); virtual void vf148(); virtual void vf14C();
    virtual void vf150(); virtual void vf154(); virtual void vf158(); virtual void vf15C();
    virtual void vf160(); virtual void vf164(); virtual void vf168(); virtual void vf16C();
    virtual void vf170(); virtual void vf174(); virtual void vf178(); virtual void vf17C();
    virtual void vf180(); virtual void vf184(); virtual void vf188(); virtual void vf18C();
    virtual void vf190(); virtual void vf194(); virtual void vf198();
    virtual bool CanGlow();
    int ForScript_IsDead();
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
};



extern CClientExoApp* g_clientExoApp;
extern int g_selectedTarget;
void* GetControlledCreature();

extern CClientExoApp* g_clientExoApp;

// object: the action source (vf4 gives the creature, vf9 gives another object)
class ActionSource {
public:
    int pad0[4];
    unsigned char kind;      // +0x14
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void* vf9();
};

// creature-like object
class Creature {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual short vf64(int a);
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual int vf116();
};

// From src/GameModes/0x0070C0E0_GameModeExplore_HandleMessage_CenterOnMainPartyMemberMessage.cpp
// FUNCTION: 0x0070C0E0
bool GameModeExplore::HandleMessage_CenterOnMainPartyMemberMessage(const ::CenterOnMainPartyMemberMessage& messageRef)
{
    void* message = (void*)&messageRef;
    CameraControllerExplore* cam = g_clientExoApp->gameModeController->cameraController;
    cam->SnapToTarget();
    return true;
}

// From src/GameModes/0x0070C7D0_GameModeExplore_GetTargetingStartObjectId.cpp
// FUNCTION: 0x0070C7D0
int GameModeExplore::GetTargetingStartObjectId()
{
    CCObject* obj = (CCObject*)g_clientExoApp->GetObjectById(controlledAttackTarget);
    if (obj != 0) {
        if (obj->CanGlow()) {
            if (obj->ForScript_IsDead() == 0) {
                return obj->attr4.Get();
            }
        }
    }
    if (g_selectedTarget == -1) {
        void* c = GetControlledCreature();
        if (c != 0) {
            c = GetControlledCreature();
            return ((CCObject*)c)->attr4.Get();
        }
        return -1;
    }
    return g_selectedTarget;
}

// From src/GameModes/0x0070CC50_GameModeExplore_GetSecondaryActionKind.cpp
// FUNCTION: 0x0070CC50
int GameModeExplore::GetSecondaryActionKind(void* object)
{
    if (object != 0) {
        ActionSource* src = (ActionSource*)object;
        switch (src->kind) {
        case 6:
        {
            CClientExoApp* app = g_clientExoApp;
            void* a = src->vf4();
            if (app->GetControlledCreature() != a) {
                CCParty* party = g_clientExoApp->GetParty();
                if (party != 0) {
                    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)object + 4);
                    unsigned int id = attr->Get();
                    if (party->IsInParty(id) == 1) {
                        return -1;
                    }
                }
                Creature* c = (Creature*)src->vf4();
                if (c != 0) {
                    int mode = g_clientExoApp->gameModeController->GetGameMode();
                    int r = c->vf116();
                    if (r == 1) {
                        return (*(int*)((char*)c + 0x790) != -1) ? 8 : 0;
                    }
                    if (((Stub*)((char*)c + 0x4e8))->GetByte_0xC() != 0) {
                        return 4;
                    }
                    if (*((char*)c + 0x860) != 0 && mode != 1) {
                        return 3;
                    }
                } else {
                    return 7;
                }
            }
            break;
        }
        case 7:
            return 7;
        case 8:
            return 0;
        case 9:
            return 0;
        case 10:
        {
            Creature* c = (Creature*)src->vf9();
            if (c != 0 && *((char*)c + 0x42c) != 0) {
                int s = (unsigned short)c->vf64(1);
                if (s != 0) {
                    bool ne = (s != 4);
                    int r = ne ? 8 : 4;
                    return r;
                }
            }
            break;
        }
        }
    }
    return 0;
}
