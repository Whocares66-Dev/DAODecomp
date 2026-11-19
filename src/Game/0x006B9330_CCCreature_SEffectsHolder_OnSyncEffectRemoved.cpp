// Candidate for 0x006B9330 CCCreature::SEffectsHolder_OnSyncEffectRemoved.

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring(const char* text);
    ~wstring();
};
}

class CCCreature;

class CDataArrays {
public:
    int GetFlag(unsigned int index);
    void SetFlag(unsigned int index, int value);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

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
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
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
    virtual void vf93();
    virtual void EndManualPlacement();

    void SetControllerInteractionCount(unsigned char count);
    bool GetSyncTreeName(void* outName);
    void ApplyAnimationTree(int kind, void* name, char flag);
    void SEffectsHolder_OnSyncEffectRemoved(void* effect);
};

// FUNCTION: 0x006B9330
void CCCreature::SEffectsHolder_OnSyncEffectRemoved(void* effect)
{
    CDataArrays* arrays = (CDataArrays*)((char*)effect + 0x54);
    if (arrays->GetFlag(1) == 1)
    {
        effect = (void*)*(unsigned int*)((char*)effect + 0x40);
        CCCreature* c = g_clientExoApp->GetCreatureById((unsigned int)effect);
        std::wstring name("");
        if (c != 0)
        {
            if (c->GetSyncTreeName(&name))
            {
                ((CCCreature*)((char*)this - 0x70))->ApplyAnimationTree(2, &name, 0);
            }
        }
        arrays->SetFlag(1, 0);
    }
    if (arrays->GetFlag(2) == 1)
    {
        arrays->SetFlag(2, 0);
        CCCreature* self = (CCCreature*)((char*)this - 0x70);
        self->SetControllerInteractionCount(1);
        self->EndManualPlacement();
    }
    if (arrays->GetFlag(0) == 1)
    {
        arrays->SetFlag(0, 0);
        CCCreature* self = (CCCreature*)((char*)this - 0x70);
        self->Play(1, 1.0f, -2.0f, 1);
    }
}
