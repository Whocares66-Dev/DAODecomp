#include "GUI/GUILoading.h"
#include "Messages/MessageObserver.h"
#define HasMember(...) HasMember(__VA_ARGS__); static const int hasMemberPureSpecifier
#define GetMemberId(...) GetMemberId(__VA_ARGS__); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "GUI/GUIScene.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

namespace Messages {
__forceinline MessageReceiver::~MessageReceiver() {}
}

namespace Messages {
__forceinline MessageObserver::~MessageObserver() {}
}

namespace SmartData {
class HashBase {
public:
    virtual ~HashBase();
    int unk4;
};
}

class TlkString;

namespace SmartData {
class IAttribute;
}

namespace GUI {
class SubA {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    int a;
};
}

namespace GUI {
class SubB {
public:
    virtual void OnNotify(void* attribute);
    int b[4];
};
}


// From src/GUI/0x00728570_GUI_GUILoading_GUILoading.cpp
// FUNCTION: 0x00728570
GUI::GUILoading::~GUILoading()
{
}

// From src/GUI/0x00728690_GUI_GUILoading_GUILoading_constGUILoading.cpp
// FUNCTION: 0x00728690
GUI::GUILoading::GUILoading(const GUILoading& other)
    : GUIScene(other), GUILoading_data(other.GUILoading_data)
{
}

// From src/GUI/0x00728850_GUI_GUILoading_Clone.cpp
// FUNCTION: 0x00728850
SmartData::SmartObject* GUI::GUILoading::Clone()
{
    return new GUILoading(*this);
}
