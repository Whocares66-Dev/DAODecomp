class CCCreatureStats;

namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
};
}

class Stub {
public:
    int* GetAddress_0xC();
};

extern "C" void __cdecl _invalid_parameter_noinfo();

class PropObj;

struct Slot {
    PropObj* ptr;
    bool Valid() const { return ptr != 0; }
};

__forceinline bool IsSet(PropObj* const& r) { return r != 0; }

class CreatureProperties {
public:
    int pad0;
    PropObj** begin;
    PropObj** pend;
    char pad3[0x14];
    unsigned char dirty;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(pend - begin); }
    PropObj*& Idx(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    PropObj** At(unsigned int n) {
        if (!(n < size())) return &s_default;
        return &Idx(n);
    }
    bool Has7() {
        return 7 < size() && *At(7) != 0;
    }
    static PropObj* s_default;
    PropObj** GetProperty(int id);
};

class PropObj {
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
    virtual void vf2C(float v);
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
    virtual void ReleaseAnimationState();
    virtual int IsDead();

    int pad0[(0x7C4 - 4) / 4];
    SmartData::Attribute<CCCreatureStats*> stats;  // 0x7C4
    void SetMaxHealth(int value);
};

// FUNCTION: 0x006AB5B0
void CCCreature::SetMaxHealth(int value)
{
    if (stats.Get() != 0)
    {
        float fv = (float)value;
        Stub* s = (Stub*)&stats;
        int* obj = *(int**)s->GetAddress_0xC();
        CreatureProperties* props = (CreatureProperties*)((char*)obj + 0x190);
        if (props->size() > 7 && *props->At(7) != 0)
        {
            PropObj** pp = props->GetProperty(7);
            PropObj* o = *pp;
            o->vf2C(fv);
        }
        props->dirty = 1;
    }
}
