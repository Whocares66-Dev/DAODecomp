#include "GUI/GUISaveLoad.h"
#include "ECBase/ECString.h"
#include <string>
#include "Messages/MessageObserver.h"
#define HasMember(id)                                                                                                  \
    HasMember(id);                                                                                                     \
    static const int hasMemberPureSpecifier
#define GetMemberId(name)                                                                                              \
    GetMemberId(name);                                                                                                 \
    static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "SaveLoadProxy.h"
#include "GUI/GUIScene.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

namespace SmartData
{
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                  InternalStorage, ObserverNotification>
    ObjectAttribute;
}

class ClientExoApp
{
  public:
    int pad0[0x54];
    SaveLoadProxy *saveLoadProxy;
};

extern ClientExoApp *g_clientExoApp;

// From src/GUI/0x0072DE80_GUI_GUISaveLoad_GUISaveLoad.cpp
// FUNCTION: 0x0072DE80
GUI::GUISaveLoad::GUISaveLoad() : GUIScene(L"SaveLoad", L"SaveLoad", 5, 0, 0)
{
}

// From src/GUI/0x0072DF40_GUI_GUISaveLoad_GUISaveLoad.cpp
// FUNCTION: 0x0072DF40
GUI::GUISaveLoad::~GUISaveLoad()
{
}

// From src/GUI/0x0072DFB0_GUI_GUISaveLoad_Close.cpp
// FUNCTION: 0x0072DFB0
void GUI::GUISaveLoad::Close()
{
    GUI::GUIScene::Close();
    g_clientExoApp->saveLoadProxy->SetMode(0);
}
