#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// The recovered headers embed incompatible dependency declarations.
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"

#include "Messages/Observer.h"

#include "Messages/Observable.h"




namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(void* parent);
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
class GUISkills : public GUI::GUIScene {
public:
    GUISkills(void* parent) : GUI::GUIScene(parent) {}
    virtual Messages::ClassInfo* GetClassInfo();
    virtual SmartData::SmartObject* Clone();
    virtual int RegisterClass();
    virtual ~GUISkills();
    virtual void* OnShow();
    virtual void* Close();
    int pad0[(0xc0 - sizeof(GUI::GUIScene)) / 4];
};
}

// FUNCTION: 0x0072FC90
SmartData::SmartObject* GUI::GUISkills::Clone()
{
    return new GUISkills(this);
}
