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
    virtual void OnNotified(void* message) = 0;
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
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void* OnShow();
    virtual void* Close();
    virtual void* Hide();
    static void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
};
}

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
    virtual void* OnShow();
    virtual void* Close();
};
}

GUI::GUISpellsTalents::ClassNode GUI::GUISpellsTalents::s_classInfo;

__forceinline void* GUI::GUISpellsTalents::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}

// FUNCTION: 0x0072FED0
void* GUI::GUISpellsTalents::RegisterClass()
{
    this->GUI::GUISpellsTalents::GetClassInfo();
    if (s_classInfo.unk0 == -1) {
        int* p = (int*)GUI::GUIScene::GetClassInfo();
        if (*p == -1) {
            return this->SmartData::SmartObject::RegisterClass();
        }
    }
}
