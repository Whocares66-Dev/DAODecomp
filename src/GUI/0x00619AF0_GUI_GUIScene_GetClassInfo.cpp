namespace Messages {
struct ClassNode {
    int unk0;
    void* parent;
};

class MessageReceiver {
public:
    static ClassNode s_classInfo;
};

class MessageObserver {
public:
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

namespace SmartData {
class SmartObject {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
    int pad0[(0x28 - 0x4) / 4];
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
    static SmartData::SmartObject::ClassNode s_classInfo;
};
}

Messages::ClassNode Messages::MessageReceiver::s_classInfo;
Messages::ClassNode Messages::MessageObserver::s_classInfo;
int Messages::MessageObserver::GetClassInfo::s_guard;
SmartData::SmartObject::ClassNode SmartData::SmartObject::s_classInfo;
SmartData::SmartObject::ClassNode GUI::GUIScene::s_classInfo;

extern int DAT_00c1d1b8;

// FUNCTION: 0x00619AF0
void* GUI::GUIScene::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00c1d1b8 & 1) == 0) {
            DAT_00c1d1b8 = DAT_00c1d1b8 | 1;
            if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
                Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}
