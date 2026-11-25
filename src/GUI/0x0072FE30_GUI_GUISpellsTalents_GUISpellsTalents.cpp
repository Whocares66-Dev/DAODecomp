#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
#include "Messages/MessageObserver.h"

#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observable.h"




namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void* OnShow();
    virtual void* Close();
    virtual void* Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual SmartData::SmartObject* Clone();
    virtual int RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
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
    virtual SmartData::SmartObject* Clone();
    virtual int RegisterClass();
    virtual ~GUISpellsTalents();
    virtual void* OnShow();
    virtual void* Close();
};
}

// FUNCTION: 0x0072FE30
GUI::GUISpellsTalents::~GUISpellsTalents() {
}



