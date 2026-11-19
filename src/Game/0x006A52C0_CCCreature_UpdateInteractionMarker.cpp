// Candidate for 0x006A52C0 CCCreature::UpdateInteractionMarker.

class CCObject;

namespace GUI {
class GUIFloatyLayer {
public:
    unsigned int AddFloaty(CCObject* owner, int kind);
};
}

class FloatyLayer {
public:
    static GUI::GUIFloatyLayer* Get();
};

class Stub {
public:
    float GetFloat_0xC();
};

class SubActionProgress {
public:
    char pad0[4];
    float progress;          // 0x04
    char pad1[0xC];
    unsigned char interrupted;  // 0x14
};

bool __cdecl IsObjectNearCameraFocus(CCObject* obj);

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual unsigned char IsActive();
};

class CCCreature {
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
    virtual void vf64();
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
    virtual SubActionProgress* GetOrCreateSubActionProgress();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual bool IsPickable();
    virtual void vf101();
    virtual void vf102();
    virtual bool CanGlow();
    virtual bool IsWithinCameraRange();
    virtual void vf105();
    virtual void UpdateInteractionMarker(bool force, int unused);
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual int IsDead();

    char pad0[0x70 - 4];
    SEffectsHolder effects;      // 0x070
    char pad1[0x1AC - 0x74];
    unsigned char visible;       // 0x1AC
    char pad2[0x421 - 0x1AD];
    unsigned char deactivationPending;  // 0x421
    char pad3[0x42D - 0x422];
    unsigned char highlighted;   // 0x42D
    char pad4[0xA10 - 0x42E];
    unsigned char cursorTargeted;  // 0xA10
    char pad5[0xC68 - 0xA11];
    unsigned int interactionFloaty;  // 0xC68

    void CreateStatsFloaty();
    void DestroyStatsFloaty();
};

// FUNCTION: 0x006A52C0
void CCCreature::UpdateInteractionMarker(bool force, int unused)
{
    bool create = false;
    if (cursorTargeted != 0 || highlighted != 0 || force)
    {
        bool active = effects.IsActive() ? true : false;
        active = active && deactivationPending == 0;
        bool ok = (!IsDead() && IsPickable() && CanGlow()) ? true : false;
        if (active && ok && visible != 0 && IsWithinCameraRange() && IsObjectNearCameraFocus((CCObject*)this))
            create = true;
    }
    if (create)
        CreateStatsFloaty();
    else
        DestroyStatsFloaty();
    {
        SubActionProgress* p = GetOrCreateSubActionProgress();
        float v = ((Stub*)&p->progress)->GetFloat_0xC();
        if (v == 0.0f && GetOrCreateSubActionProgress()->interrupted == 0)
            return;
    }
    if (interactionFloaty == 0)
    {
        interactionFloaty = FloatyLayer::Get()->AddFloaty((CCObject*)this, 4);
    }
}
