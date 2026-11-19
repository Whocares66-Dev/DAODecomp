// Candidate for 0x0061C4F0 GUI::GUILogin::ClearLanguageList. Check: python tools/daocheck.py <this file>

struct unk_ptr;

class Stub {
public:
    void* GetAddress_0xC();
};

namespace ECBase {
template <class T>
class ECDynArray {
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
    void DestroyAll(char freeStorage);
};
}

namespace GUI {
class GUILogin {
public:
    char pad0[0x2c4];
    ECBase::ECDynArray<unk_ptr> languageList;
    void ClearLanguageList();
};
}

// FUNCTION: 0x0061C4F0
void GUI::GUILogin::ClearLanguageList() {
    ECBase::ECDynArray<unk_ptr>* arr = &languageList;
    ((ECBase::ECDynArray<unk_ptr>*)((Stub*)arr)->GetAddress_0xC())->DestroyAll('\0');
    arr->unk9();
}
