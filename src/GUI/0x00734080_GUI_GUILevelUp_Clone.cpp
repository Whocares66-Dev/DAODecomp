// Candidate for 0x00734080 GUI::GUILevelUp::Clone.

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

class GUIScene : public Messages::MessageReceiver, public Messages::Observer,
                 public SmartData::Interface1C, public SmartData::Interface20 {
public:
    GUIScene(const GUIScene& src);
    virtual void OnNotify(void* message);
    char pad[0xCC - 0x30];
};

class GUICharGenBase : public GUIScene {
public:
    GUICharGenBase(const GUICharGenBase& src) : GUIScene(src) { field0xC0 = src.field0xC0; }
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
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
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUILevelUp() {}
    virtual void Slot0() {}
};

}

// FUNCTION: 0x00734080
void* GUI::GUILevelUp::Clone()
{
    return new GUILevelUp(*this);
}
