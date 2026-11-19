namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    void* GetText();
    int unk0;
    int unk1;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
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
    virtual void SetText(const std::wstring& s);
};

class TextPtrSink {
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
    virtual void SetText(void* text);
};

class ContentManager {
public:
    void MarkStatusDirty();
    void Refresh(char refresh_wallet, char refresh_content);
};

class OnlineFeatures {
public:
    char pad0[0x61];
    unsigned char unk61;
    char pad1[0x6d20 - 0x62];
    ContentManager* contentManager;
    void LogoutByPlayer();
    void SetPrcRebootFlag(unsigned char connecting);
};

class Stub {
public:
    void NoOp();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class GUILogin {
public:
    char pad0[0xe8];
    TextPtrSink sink0e8;
    int pad1[(0x138 - 0xec) / 4];
    TextSink sink138;
    int pad2[(0x160 - 0x13c) / 4];
    TextSink sink160;
    bool HandleMessage_DoLogoutMessage(void* message);
};
}

// FUNCTION: 0x0061AE50
bool GUI::GUILogin::HandleMessage_DoLogoutMessage(void* message) {
    EclipseGame* game = EclipseGame::Get();
    OnlineFeatures* features = game->GetOnlineFeatures();
    features->LogoutByPlayer();
    {
        std::wstring s(L"");
        sink138.SetText(s);
    }
    {
        std::wstring s(L"");
        sink160.SetText(s);
    }
    sink0e8.SetText(LocString(0x5c60f).GetText());
    if (EclipseGame::Get() != 0) {
        EclipseGame* g = EclipseGame::Get();
        OnlineFeatures* f = g->GetOnlineFeatures();
        ((Stub*)f)->NoOp();
        g = EclipseGame::Get();
        f = g->GetOnlineFeatures();
        ContentManager* cm = f->contentManager;
        if (cm != 0) {
            cm->MarkStatusDirty();
            cm->Refresh(0, 1);
        }
        EclipseGame::Get()->GetOnlineFeatures()->SetPrcRebootFlag(0);
        g = EclipseGame::Get();
        f = g->GetOnlineFeatures();
        f->unk61 = 1;
    }
    return true;
}
