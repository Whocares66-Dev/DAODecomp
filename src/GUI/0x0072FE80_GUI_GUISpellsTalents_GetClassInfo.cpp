// These legacy headers overlap the declarations in MessageObserver.h.
namespace LegacyObserver {
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
}
namespace LegacyMessageReceiver {
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
}
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

namespace SmartData {
class AttrA {
public:
    virtual void* GetOwner();
    virtual ~AttrA();
};

class AttrPair : public AttrA, public LegacyObserver::Messages::Observable {
public:
    virtual ~AttrPair();
};

class SmartObject : public Messages::MessageObserver, public AttrPair {
public:
    virtual Messages::ClassInfo* GetClassInfo();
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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
};
}

namespace GUI {
class GUISpellsTalents : public GUI::GUIScene {
public:
    typedef Messages::ClassInfo ClassNode;
    static ClassNode s_classInfo;
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUISpellsTalents();
    virtual void* OnShow();
    virtual void* Close();
};
}

GUI::GUISpellsTalents::ClassNode GUI::GUISpellsTalents::s_classInfo;

// FUNCTION: 0x0072FE80
Messages::ClassInfo* GUI::GUISpellsTalents::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = this->GUI::GUIScene::GetClassInfo();
    }
    return &s_classInfo;
}
