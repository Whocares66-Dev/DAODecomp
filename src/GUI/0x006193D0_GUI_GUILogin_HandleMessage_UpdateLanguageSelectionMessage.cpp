// Candidate for 0x006193D0 GUI::GUILogin::HandleMessage_UpdateLanguageSelectionMessage.

namespace GUI {

class LanguageHandlerA {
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
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void SetLanguage(void* value);
};

class LanguageHandlerB {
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
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void SetEnabled(int value);
};

class GUILogin {
public:
    int pad0[0x1f0 / 4];
    LanguageHandlerA languageHandlerA;
    int pad1[(0x288 - 0x1f4) / 4];
    LanguageHandlerB languageHandlerB;
    bool HandleMessage_UpdateLanguageSelectionMessage(void* message);
};

}

// FUNCTION: 0x006193D0
bool GUI::GUILogin::HandleMessage_UpdateLanguageSelectionMessage(void* message) {
    languageHandlerA.SetLanguage(*(void**)((char*)message + 4));
    languageHandlerB.SetEnabled(1);
    return true;
}
