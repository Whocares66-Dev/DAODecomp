#include "SmartData/Attribute.h"
// Candidate for 0x0070CAD0 GameModeExplore::GetPrimaryActionKind. Check: python tools/daocheck.py <this file>



class CCParty {
public:
    int IsInParty(unsigned int id);
};

class GameModeController {
public:
    int GetGameMode();
};

#include "Stub.h"

class CCCreature {
public:
    unsigned char HasLootableBodyBag();
};

class GameObject {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void* vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8();
    virtual void* vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21();
    virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25();
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf40(); virtual void vf41();
    virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45();
    virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49();
    virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53();
    virtual void vf54(); virtual void vf55(); virtual void vf56(); virtual void vf57();
    virtual void vf58(); virtual void vf59(); virtual void vf60(); virtual void vf61();
    virtual void vf62(); virtual void vf63();
    virtual short vf64(int which);
    virtual void vf65(); virtual void vf66(); virtual void vf67(); virtual void vf68();
    virtual void vf69(); virtual void vf70(); virtual void vf71(); virtual void vf72();
    virtual void vf73(); virtual void vf74(); virtual void vf75(); virtual void vf76();
    virtual void vf77(); virtual void vf78(); virtual void vf79(); virtual void vf80();
    virtual void vf81(); virtual void vf82(); virtual void vf83(); virtual void vf84();
    virtual void vf85(); virtual void vf86(); virtual void vf87(); virtual void vf88();
    virtual void vf89(); virtual void vf90(); virtual void vf91(); virtual void vf92();
    virtual void vf93(); virtual void vf94(); virtual void vf95(); virtual void vf96();
    virtual void vf97(); virtual void vf98(); virtual void vf99(); virtual void vf100();
    virtual void vf101(); virtual void vf102(); virtual void vf103(); virtual void vf104();
    virtual void vf105(); virtual void vf106(); virtual void vf107(); virtual void vf108();
    virtual void vf109(); virtual void vf110(); virtual void vf111(); virtual void vf112();
    virtual void vf113(); virtual void vf114(); virtual void vf115();
    virtual int vf116();
    char pad4[0x428];
    unsigned char unk42c;
    char pad42d[0xbb];
    char pad4e8[0x308];
    int unk7f0;
    char pad7f4[0x6c];
    unsigned char unk860;
    char pad861[0x3ff];
    int* unkC60;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    void* GetControlledCreature();
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;
void* GetControlledCreature();

class GameModeExplore {
public:
    static int GetPrimaryActionKind(void* param_1);
};

// FUNCTION: 0x0070CAD0
int GameModeExplore::GetPrimaryActionKind(void* param_1)
{
    void* a;
    CClientExoApp* app;
    int gm;
    if (param_1 == 0) goto zero;
    GameObject* obj = (GameObject*)param_1;
    switch (((unsigned char*)param_1)[0x14]) {
    case 6: {
        app = g_clientExoApp;
        a = obj->vf4();
        if (app->GetControlledCreature() == a) {
            goto zero;
        }
        void* creature = GetControlledCreature();
        CCParty* party = g_clientExoApp->GetParty();
        if (party != 0) {
            unsigned int id = ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)param_1 + 4))->Get();
            if (party->IsInParty(id) == 1) {
                if (creature != 0 && *((GameObject*)creature)->unkC60 == 0) {
                    goto three;
                }
                return -1;
            }
        }
        GameObject* piVar8 = (GameObject*)obj->vf4();
        if (piVar8 == 0) {
            goto seven;
        }
        gm = g_clientExoApp->gameModeController->GetGameMode();
        if (piVar8->unk7f0 == 0) {
            if (piVar8->vf116() == 1) {
                unsigned char l = ((CCCreature*)piVar8)->HasLootableBodyBag();
                return (l != 0 ? -1 : 0) & 8;
            }
            if (((Stub*)piVar8->pad4e8)->GetByte_0xC() != 0) {
                return 4;
            }
            if (piVar8->unk860 != 0 && gm != 1) {
three:
                return 3;
            }
        }
        goto zero;
    }
    case 7:
seven:
        return 7;
    case 8:
    case 9:
        goto zero;
    case 10: {
        GameObject* p = (GameObject*)obj->vf9();
        if (p != 0 && p->unk42c != 0) {
            short s0 = p->vf64(0);
            short s1 = p->vf64(1);
            if (s0 != 0 || s1 != 0) {
                return 8;
            }
        }
        break;
    }
    }
zero:
    return 0;
}
