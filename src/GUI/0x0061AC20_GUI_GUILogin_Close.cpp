namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

class Stub {
public:
    void* GetAddress_0xC();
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
    virtual void Slot21(std::wstring* s);
    int pad[9];
};

class OnlineFeatures {
public:
    char pad0[0xde];
    unsigned char flagDE;
    char pad1[0x6d24 - 0xdf];
    void* ptr6d24;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class BuyDownloadMessage {
public:
    BuyDownloadMessage();
    ~BuyDownloadMessage();
    char pad[0x20];
};

namespace Messages {
bool Send(void* param_1, void* param_2);
}

namespace GUI {
class GUIScene {
public:
    void Close();
    char padGS[0x2e0];
};

class GUILogin : public GUIScene {
public:
    Stub stub2e0;
    bool flag308;
    void Close();
};
}

// FUNCTION: 0x0061AC20
void GUI::GUILogin::Close() {
    GUIScene::Close();
    if (((int*)stub2e0.GetAddress_0xC())[5] != 0) {
        if (EclipseGame::Get() != 0 && EclipseGame::Get()->GetOnlineFeatures()->flagDE != 0) {
            OnlineFeatures* features = EclipseGame::Get()->GetOnlineFeatures();
            void* p = features->ptr6d24;
            if (p != 0) {
                BuyDownloadMessage msg;
                ((std::wstring*)((char*)&msg + 4))->operator=(*(std::wstring*)stub2e0.GetAddress_0xC());
                Messages::Send(&msg, p);
            }
        }
        if (!flag308) {
            std::wstring tmp(L"");
            stub2e0.Slot21(&tmp);
        }
    }
}
