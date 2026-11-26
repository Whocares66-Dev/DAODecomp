// These legacy headers contain incompatible declarations of the same classes.
// Isolate them while using MessageObserver's declarations for the object hierarchy.
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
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
    static Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~GUISpellsTalents();
    virtual void* OnShow();
    virtual void* Close();
};
}

GUI::GUISpellsTalents::ClassNode GUI::GUISpellsTalents::s_classInfo;

__forceinline Messages::ClassInfo* GUI::GUISpellsTalents::GetClassInfo()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    return reinterpret_cast<Messages::ClassInfo*>(&s_classInfo);
}

// FUNCTION: 0x0072FED0
int GUI::GUISpellsTalents::RegisterClass()
{
    this->GUI::GUISpellsTalents::GetClassInfo();
    if (s_classInfo.unk0 == -1) {
        int* p = (int*)GUI::GUIScene::GetClassInfo();
        if (*p == -1) {
            return this->SmartData::SmartObject::RegisterClass();
        }
    }
}
