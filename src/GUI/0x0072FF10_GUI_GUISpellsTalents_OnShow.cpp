namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
};
}

namespace Messages {
class Observable {
public:
    virtual void* GetOwner2();
    virtual void AddObserver(void* observer);
};
}

namespace SmartData {
class AttrA {
public:
    virtual void* GetOwner();
    virtual ~AttrA();
};

class AttrPair : public AttrA, public Messages::Observable {
public:
    virtual ~AttrPair();
};

class SmartObject : public Messages::MessageObserver, public AttrPair {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};

class Attribute {
public:
    void* Get();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void* Close();
    virtual void* Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
};
}

class Widget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54(int arg);
};

class Source74 {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54(std::wstring* s);
};

class Panel {
public:
    char pad0[0x248];
    Widget w248;
};

class CCCreatureStats {
public:
    bool ClassHasMana();
};

class CCCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute attr7c4;
};

class CCParty;

class CClientExoApp {
public:
    char pad0[0x158];
    Panel* f158;
    CCParty* GetParty();
    int GetControlledCreatureId();
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUISpellsTalents : public GUI::GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUISpellsTalents();
    virtual void OnShow();
    virtual void* Close();
    int pad0[(0x74 - 0x24) / 4];
    Source74 s74;
};
}

// FUNCTION: 0x0072FF10
void GUI::GUISpellsTalents::OnShow()
{
    Panel* panel = g_clientExoApp->f158;
    g_clientExoApp->GetParty();
    int id;
    if (g_clientExoApp == 0) {
        id = -1;
    } else {
        id = g_clientExoApp->GetControlledCreatureId();
    }
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        {
            std::wstring s("abilities");
            this->s74.vf54(&s);
        }
        CCCreatureStats* stats = (CCCreatureStats*)creature->attr7c4.Get();
        if (stats->ClassHasMana()) {
            if (panel != 0) {
                panel->w248.vf54(2);
            }
        } else {
            if (panel != 0) {
                panel->w248.vf54(1);
            }
        }
    }
    GUIScene::OnShow();
}
