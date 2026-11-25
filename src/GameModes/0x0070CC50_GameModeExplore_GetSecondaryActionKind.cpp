#include "SmartData/Attribute.h"
// Candidate for 0x0070CC50 GameModeExplore::GetSecondaryActionKind.



class CCParty {
public:
    int IsInParty(unsigned int id);
};

class GameModeController {
public:
    int GetGameMode();
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    CCParty* GetParty();
    void* GetControlledCreature();
};

#include "Stub.h"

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

#include <GameModeExplore.h>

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
