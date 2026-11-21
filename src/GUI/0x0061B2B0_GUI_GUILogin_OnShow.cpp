namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& s);
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    void* GetText();
    int hdr[2];
    std::wstring str;
    int tail;
};

class TextSink {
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
    virtual void Set(int v);
    void* GetAddress_0xC();
};

class OnlineFeatures {
public:
    char pad0[0xdd];
    unsigned char flagDD;
    char pad1[0x6b94 - 0xde];
    char text6b94[0x14];
    int v6ba8;
    void ClearSavedLogin();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class GUIScene {
public:
    virtual void* GetClassInfo();
    void OnShow();
    int pad[(0xc0 - 4) / 4];
};

class GUILogin : public GUIScene {
public:
    char pad0[0xe8 - 0xc0];
    TextSink sE8;
    char pad1[0x110 - 0xec];
    TextSink s110;
    char pad2[0x138 - 0x114];
    TextSink s138;
    char pad3[0x160 - 0x13c];
    TextSink s160;
    char pad4[0x210 - 0x164];
    TextSink s210;
    void OnShow();
};
}

// FUNCTION: 0x0061B2B0
void GUI::GUILogin::OnShow() {
    std::wstring local2c;
    if (EclipseGame::Get() != 0) {
        if (*(int*)((char*)sE8.GetAddress_0xC() + 0x14) == 0 ||
            EclipseGame::Get()->GetOnlineFeatures()->flagDD == 0) {
            sE8.Set((int)LocString(0x5c60f).GetText());
        }
        if (EclipseGame::Get()->GetOnlineFeatures()->v6ba8 != 0) {
            local2c = *(std::wstring*)EclipseGame::Get()->GetOnlineFeatures()->text6b94;
            if (EclipseGame::Get()->GetOnlineFeatures()->flagDD != 0) {
                std::wstring stars(L"********");
                s138.Set((int)&stars);
            } else {
                { std::wstring empty1(L""); s138.Set((int)&empty1); }
                { std::wstring empty2(L""); s160.Set((int)&empty2); }
                EclipseGame::Get()->GetOnlineFeatures()->ClearSavedLogin();
            }
        } else {
            local2c = *(std::wstring*)EclipseGame::Get()->GetOnlineFeatures()->text6b94;
        }
        s210.Set(1);
    }
    s110.Set((int)&local2c);
    GUI::GUIScene::OnShow();
}
