#include "GUI/GUILightLoading.h"
#include "ECBase/ECString.h"
#include <hash_map>
#define HasMember(id) HasMember(id); static const int HasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int GetMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observable.h"
#include <string>
#define HasMember(arg) HasMember(arg); static const int hasMemberSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdSpecifier
#include "Messages/MessageObserver.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
}


// From src/GUI/0x007280B0_GUI_GUILightLoading_GUILightLoading.cpp
// FUNCTION: 0x007280B0
GUI::GUILightLoading::GUILightLoading()
    : GUIScene(L"LightLoading", L"load_light", 8, 1, 0x10)
{
}

// From src/GUI/0x00728170_GUI_GUILightLoading_GUILightLoading.cpp
// FUNCTION: 0x00728170
GUI::GUILightLoading::~GUILightLoading() {}
