#include "GUI/GUIWorldMap.h"
#include "ECBase/ECString.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "GuiMovie.h"
#include "GUI/ScaleformManager.h"

#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier

#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier

#undef GetMemberId

#undef HasMember

#define INHERITED_SLOT(method, args) method args; static const int method##PureSpecifier

#define HasMember(id) INHERITED_SLOT(HasMember, (id))

#define GetMemberId(name) INHERITED_SLOT(GetMemberId, (name))

#define GetTypeTag() INHERITED_SLOT(GetTypeTag, ())

#define SetFromAttribute(other) INHERITED_SLOT(SetFromAttribute, (other))

#define NotifyObservers() INHERITED_SLOT(NotifyObservers, ())

#undef NotifyObservers

#undef SetFromAttribute

#undef GetTypeTag

#undef INHERITED_SLOT

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
}


extern GUI::ScaleformManager* g_scaleformManager;

// From src/GUI/0x0072ECE0_GUI_GUIWorldMap_GUIWorldMap.cpp
// FUNCTION: 0x0072ECE0
GUI::GUIWorldMap::GUIWorldMap()
    : GUIScene(L"WorldMap", L"WorldMap", 3, 8, 0x10)
{
}

// From src/GUI/0x0072EDA0_GUI_GUIWorldMap_GUIWorldMap.cpp
// FUNCTION: 0x0072EDA0
GUI::GUIWorldMap::~GUIWorldMap() {}

// FUNCTION: 0x0072EDC0
bool GUI::GUIWorldMap::PollTravelDone()
{
    char travelling = 0;
    volatile char fallback = 0;
    int buf[4];
    GuiMovie* movie;
    {
        movie = g_scaleformManager->FindMovie(L"WorldMap");
    }
    if (movie != 0) {
        buf[0] = 0;
        if (movie->Invoke("WorldMap.GetTravelling", (GFxValue *)(&buf[0]), 0, 0)) {
            travelling = ((char*)buf)[8];
        }
        bool ok = movie->Invoke("WorldMap.GetAnimating", (GFxValue *)(&buf[0]), 0, 0);
        char animating = ok ? ((char*)buf)[8] : fallback;
        if (travelling != 0) {
            if (animating == 0) {
                movie->Invoke("WorldMap.AreaLoadedNotify", (GFxValue *)(&buf[0]), 0, 0);
            }
            return false;
        }
    }
    return true;
}
