namespace std {
struct wstring {
    int pad[7];
    wstring& operator=(const wstring* other);
};
}

class Core {
public:
    int unk0;
    int begin;
    int end;
    template<class T> T* VectorAtOrEmpty(unsigned int index);
    int Size() { return begin == 0 ? 0 : (end - begin) / 0x1c; }
};

struct ShowCreditsData {
    int unk0;
    unsigned int index;
};

class UIScene {
public:
    char pad0[0xf8];
    std::wstring name;
};

namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual UIScene* FindScene(int id);
    void ShowAndPushScene(unsigned int sceneId);
};
}

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class SoundSub {
public:
    char pad0[0x95];
    bool flag95;
};

class SoundManager {
public:
    char pad0[0x120];
    SoundSub* sub120;
    static SoundManager* Get();
};

class GameModePregame {
public:
    int pad0[0xb8 / 4];
    Core memberB8;
    bool HandleMessage_ShowCreditsMessage(ShowCreditsData* msg);
};

// FUNCTION: 0x0064D050
bool GameModePregame::HandleMessage_ShowCreditsMessage(ShowCreditsData* msg)
{
    UIScene* scene = g_clientExoApp->guiSystem->FindScene(0x3e);
    if (scene != 0) {
        if (msg->index < memberB8.Size()) {
            std::wstring* s = memberB8.VectorAtOrEmpty<std::wstring>(msg->index);
            scene->name = s;
            SoundManager* sm = SoundManager::Get();
            sm->sub120->flag95 = msg->index != 0;
            g_clientExoApp->guiSystem->ShowAndPushScene(0x3e);
        }
    }
    return true;
}
