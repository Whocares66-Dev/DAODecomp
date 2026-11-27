#include "GUI/GUIJournal.h"
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "GUI/GUIScene.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

#undef GetClassInfo

#undef RegisterClass

#define HasMember(args) HasMember(args); static const int hasMemberPureSpecifier

#define GetMemberId(args) GetMemberId(args); static const unsigned int memberIdPureSpecifier

#undef GetMemberId

#undef HasMember

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};
}


namespace GUI {
class PRCSubBase {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
};
}


namespace GUI {
class PRCSub : public PRCSubBase {
public:
    virtual void SetContent(const void* p);
};
}


// From src/GUI/0x00707F10_GUI_GUIJournal_GUIJournal.cpp
// FUNCTION: 0x00707F10
GUI::GUIJournal::~GUIJournal()
{
}

// FUNCTION: 0x007080F0
GUI::GUIJournal::GUIJournal(const GUIJournal& other)
    : GUIScene(other), a0c0(other.a0c0), a0e8(other.a0e8), b110(other.b110), a120(other.a120),
      a148(other.a148), a170(other.a170), a198(other.a198), a1c0(other.a1c0), a1e8(other.a1e8),
      a210(other.a210), a238(other.a238), b248(other.b248), a258(other.a258)
{
}

// From src/GUI/0x00708360_GUI_GUIJournal_Clone.cpp
// FUNCTION: 0x00708360
SmartData::SmartObject* GUI::GUIJournal::Clone()
{
    return new GUI::GUIJournal(*this);
}
