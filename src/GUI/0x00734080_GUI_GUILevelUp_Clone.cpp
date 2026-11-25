// Candidate for 0x00734080 GUI::GUILevelUp::Clone.

#include "GUI/GUIScene.h"
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class Interface1C {
public:
    virtual void Slot0();
};
class Interface20 {
public:
    virtual void Slot0();
};
}

namespace GUI {


class GUICharGenBase : public GUIScene {
public:
    GUICharGenBase(const GUICharGenBase& src) : GUIScene(src) { field0xC0 = src.field0xC0; }
    virtual Messages::ClassInfo* GetClassInfo();
    virtual SmartData::SmartObject* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void OnShow();
    virtual void Close();
    int field0xC0;
};

class GUILevelUp : public GUICharGenBase {
public:
    GUILevelUp(const GUILevelUp& src);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual SmartData::SmartObject* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUILevelUp() {}
    virtual void Slot0() {}
};

}

// FUNCTION: 0x00734080
SmartData::SmartObject* GUI::GUILevelUp::Clone()
{
    return new GUILevelUp(*this);
}
