namespace ECBase {
template<class T>
class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};
}

class unk_ptr;

class CountryListHandle {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    ECBase::ECDynArray<unk_ptr>* GetAddress_0xC();
};

namespace GUI {
class GUILogin {
public:
    int pad0[0x2a8 / 4];
    CountryListHandle countryList;
    void ClearCountryList();
};
}

// FUNCTION: 0x0061C4C0
void GUI::GUILogin::ClearCountryList() {
    countryList.GetAddress_0xC()->DestroyAll(0);
    countryList.unk9();
}
