// Candidate for 0x006920B0 GameModeCutscene::ClearSubtitle. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    char pad0[0x14];
    int unk14;
    bool operator==(void* other);
};
}

class SubtitleAttr {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void GetText(std::wstring* out);
    void* GetAddress_0xC();
};

class GameModeCutscene {
public:
    char pad0[0xa4];
    SubtitleAttr subtitleText;
    void ClearSubtitle(ECBase::ECString* text);
};

// FUNCTION: 0x006920B0
void GameModeCutscene::ClearSubtitle(ECBase::ECString* text)
{
    if (text->unk14 != 0) {
        void* other = subtitleText.GetAddress_0xC();
        if (!(*text == other)) return;
    }
    std::wstring s(L"");
    subtitleText.GetText(&s);
}
