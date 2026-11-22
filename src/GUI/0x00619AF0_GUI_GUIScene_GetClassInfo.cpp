#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

inline Messages::ClassInfo* Messages::MessageObserver::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    return &s_classInfo;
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


Messages::ClassInfo Messages::MessageObserver::s_classInfo;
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
            static_cast<Messages::MessageObserver*>(0)->Messages::MessageObserver::GetClassInfo();
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}
