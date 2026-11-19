// Candidate for 0x005BF000 FMODEventCallback. Check: python tools/daocheck.py <this file>

namespace std {
struct wstring {
    char pad[28];
    wstring();
    ~wstring();
};
}

class FMODEventObject {
public:
    // slots 0..41 are not identified; slot 42 (+0xa8) is called with (int* result, std::wstring* name)
    virtual void unk_slot00() {}
    virtual void unk_slot01() {}
    virtual void unk_slot02() {}
    virtual void unk_slot03() {}
    virtual void unk_slot04() {}
    virtual void unk_slot05() {}
    virtual void unk_slot06() {}
    virtual void unk_slot07() {}
    virtual void unk_slot08() {}
    virtual void unk_slot09() {}
    virtual void unk_slot10() {}
    virtual void unk_slot11() {}
    virtual void unk_slot12() {}
    virtual void unk_slot13() {}
    virtual void unk_slot14() {}
    virtual void unk_slot15() {}
    virtual void unk_slot16() {}
    virtual void unk_slot17() {}
    virtual void unk_slot18() {}
    virtual void unk_slot19() {}
    virtual void unk_slot20() {}
    virtual void unk_slot21() {}
    virtual void unk_slot22() {}
    virtual void unk_slot23() {}
    virtual void unk_slot24() {}
    virtual void unk_slot25() {}
    virtual void unk_slot26() {}
    virtual void unk_slot27() {}
    virtual void unk_slot28() {}
    virtual void unk_slot29() {}
    virtual void unk_slot30() {}
    virtual void unk_slot31() {}
    virtual void unk_slot32() {}
    virtual void unk_slot33() {}
    virtual void unk_slot34() {}
    virtual void unk_slot35() {}
    virtual void unk_slot36() {}
    virtual void unk_slot37() {}
    virtual void unk_slot38() {}
    virtual void unk_slot39() {}
    virtual void unk_slot40() {}
    virtual void unk_slot41() {}
    virtual void unk_slot42(int* result, std::wstring* name);
};

// FUNCTION: 0x005BF000
int __stdcall FMODEventCallback(int a1, int eventType, int a3, int* out, FMODEventObject* obj)
{
    if (obj != 0 && eventType == 10) {
        int r = -1;
        std::wstring name;
        obj->unk_slot42(&r, &name);
        *out = r;
    }
    return 0;
}
