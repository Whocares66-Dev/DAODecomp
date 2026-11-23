// The consolidated action header retains its original std::wstring ABI.
// Give the verified header's basic_string typedef a distinct local spelling.
#define wstring VerifiedWString
#include "ECBase/ECString.h"
#include "Gff4/StructReader.h"
#undef wstring
#include "../../include/EC/Cutscene/Actor/ActionAnimateFace.h"

namespace FacialAnimation { class FacialAnimationManager { public: virtual ~FacialAnimationManager(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual bool LoadAnimSet(void*); virtual void Slot9(void*); static FacialAnimationManager* Get(); }; }

// Numeric formatting and concatenation are game-specific string entry points.
// They operate on the same 0x1c-byte storage as the verified ECString.
struct FaceStringOperations {
    ECBase::ECString& FUN_004C2840(unsigned long value, const wchar_t* format);
    std::wstring FUN_004C3420(const wchar_t* rhs);
};
struct FaceFormattedString {
    unsigned long storage[sizeof(ECBase::ECString) / sizeof(unsigned long)];
    FaceFormattedString(unsigned long value, ECBase::ECString*& result) {
        result = &((FaceStringOperations*)storage)->FUN_004C2840(value, 0);
    }
    ~FaceFormattedString() { ((std::wstring*)storage)->~wstring(); }
};

#include <stddef.h>
namespace {
typedef EC::Cutscene::Actor::ActionAnimateFace StdLayoutClass0;
typedef char StdOffset0_wsA[offsetof(StdLayoutClass0, wsA) == 0x28 ? 1 : -1];
typedef char StdOffset0_wsB[offsetof(StdLayoutClass0, wsB) == 0x44 ? 1 : -1];
typedef char StdOffset0_field_0x60[offsetof(StdLayoutClass0, field_0x60) == 0x60 ? 1 : -1];
typedef char StdOffset0_pad_0061[offsetof(StdLayoutClass0, pad_0061) == 0x61 ? 1 : -1];
typedef char StdOffset0_field_0x64[offsetof(StdLayoutClass0, field_0x64) == 0x64 ? 1 : -1];
typedef char StdOffset0_loc68[offsetof(StdLayoutClass0, loc68) == 0x68 ? 1 : -1];
}

// From src/Conversation/0x007CE960_EC_Cutscene_Actor_ActionAnimateFace_Stop.cpp
// FUNCTION: 0x007CE960
void EC::Cutscene::Actor::ActionAnimateFace::Stop()
{
    EC::Cutscene::FacialAnimationPlayer* p = actor->GetFacialAnimationPlayer();
    if (p != 0) {
        p->Slot7(1, 1);
    }
    field_0x60 = 0;
}

// From src/Conversation/0x007CE990_EC_Cutscene_Actor_ActionAnimateFace_SetPaused.cpp
// FUNCTION: 0x007CE990
void EC::Cutscene::Actor::ActionAnimateFace::SetPaused(bool paused)
{
    actor->GetFacialAnimationPlayer();
}

// From src/Conversation/0x007CE9A0_EC_Cutscene_Actor_ActionAnimateFace_Update.cpp
#define blk28 wsA
#define blk44 wsB
#define field_0x3C wsA.pad[5]
#define field_0x58 wsB.pad[5]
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

#undef blk28
#undef blk44
#undef field_0x3C
#undef field_0x58

// From src/Conversation/0x007D98D0_EC_Cutscene_Actor_ActionAnimateFace_ActionAnimateFace.cpp
// FUNCTION: 0x007D98D0
EC::Cutscene::Actor::ActionAnimateFace::~ActionAnimateFace()
{
    EC::Cutscene::FacialAnimationPlayer* p = actor->GetFacialAnimationPlayer();
    if (p != 0) {
        p->Slot7(0, actor->player->playedThrough == false);
        if (actor->player->skipped != false) {
            p->Slot8();
        }
    }
    FacialAnimation::FacialAnimationManager* m = FacialAnimation::FacialAnimationManager::Get();
    m->Slot9(&wsA);
    field_0x60 = 0;
}

// From src/Conversation/0x007DD1B0_EC_Cutscene_Actor_ActionAnimateFace_ActionAnimateFace.cpp
// FUNCTION: 0x007DD1B0
EC::Cutscene::Actor::ActionAnimateFace::ActionAnimateFace(Gff4::StructReader* gffStruct, EC::Cutscene::Actor* actor)
    : Action(gffStruct, actor)
{

    Gff4::StructReader* reader = (Gff4::StructReader*)gffStruct;
    loc68 = reader->GetLocalisedString(0x16, LocString());
    { ECBase::ECString* formatted; FaceFormattedString text(loc68.i4, formatted); wsB = ((FaceStringOperations*)formatted)->FUN_004C3420(L"_m"); }
    field_0x60 = 0;
    field_0x64 = 0;
    int view;
    void* field = reader->GetTemplateView().FindFieldById(0x15bc);
    if (field != 0) {
        *(unsigned char*)&actor = 0;
        field = reader->GetTemplateView().FindFieldById(0x15bc);
        unsigned char b = reader->ReadByte(field, (unsigned char*)&actor);
        field_0x64 = b;
    }
    wsA = wsB;
    if (((int*)this)[0x3c / 4] != 0 && ((int*)this)[0x58 / 4] != 0) {
        FacialAnimation::FacialAnimationManager* m = FacialAnimation::FacialAnimationManager::Get();
        m->LoadAnimSet(&wsA);
    }
    stop = 1e+10f;
}
