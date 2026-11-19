// Candidate for 0x006CF4E0 SaveLoadProxy::ClearSaves.

struct unk_ptr {};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    virtual void s0() {}
    void DestroyAll(char freeStorage);
};
}

class Stub {
public:
    virtual void s0() {}
    virtual void s1() {}
    virtual void s2() {}
    virtual void s3() {}
    virtual void s4() {}
    virtual void s5() {}
    virtual void s6() {}
    virtual void s7() {}
    virtual void s8() {}
    virtual void s9();
    void* GetAddress_0xC();
};

class Attr {
public:
    virtual void s0() {}
    virtual void s1() {}
    virtual void s2() {}
    virtual void s3() {}
    virtual void s4() {}
    virtual void s5() {}
    virtual void s6() {}
    virtual void s7() {}
    virtual void s8() {}
    virtual void s9() {}
    virtual void s10() {}
    virtual void s11() {}
    virtual void s12() {}
    virtual void s13() {}
    virtual void s14() {}
    virtual void s15() {}
    virtual void s16() {}
    virtual void s17() {}
    virtual void s18() {}
    virtual void s19() {}
    virtual void s20() {}
    virtual void s21(int);
    int unk4[3];
};

class SaveLoadProxy {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    void ClearSaves();
    char pad0[0x6c - 4];
    Attr nextManualSlot;
    Attr nextAutoSlot;
    Attr nextQuickSlot;
    Attr nextPostCampaignSlot;
    char pad1[0x134 - 0xac];
    Stub field_0x134;
};

// FUNCTION: 0x006CF4E0
void SaveLoadProxy::ClearSaves()
{
    nextManualSlot.s21(-1);
    nextAutoSlot.s21(-1);
    nextQuickSlot.s21(-1);
    nextPostCampaignSlot.s21(-1);
    ((ECBase::ECDynArray<unk_ptr>*)field_0x134.GetAddress_0xC())->DestroyAll(0);
    field_0x134.s9();
}
