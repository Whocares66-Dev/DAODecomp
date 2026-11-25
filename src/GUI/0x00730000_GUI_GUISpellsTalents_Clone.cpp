#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Some headers carry partial declarations of their dependencies. Give those
// declarations distinct names here while including each class's own header.
#include "Messages/MessageReceiver.h"

#include "Messages/Observer.h"

#include "Messages/Observable.h"

#include "Messages/MessageObserver.h"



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
class GUISpellsTalents : public GUI::GUIScene {
public:
    GUISpellsTalents(void* parent) : GUI::GUIScene(parent) {}
    virtual Messages::ClassInfo* GetClassInfo();
    virtual SmartData::SmartObject* Clone();
    virtual int RegisterClass();
    virtual ~GUISpellsTalents();
    virtual void* OnShow();
    virtual void* Close();
    int pad0[(0xc0 - sizeof(GUIScene)) / 4];
};
}

// FUNCTION: 0x00730000
SmartData::SmartObject* GUI::GUISpellsTalents::Clone()
{
    return new GUISpellsTalents(this);
}
