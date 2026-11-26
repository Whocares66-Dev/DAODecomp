#include "GUI/GUIChampionshipScoreboard.h"
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "GUI/GUIScene.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"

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


// From src/GUI/0x0072CC30_GUI_GUIChampionshipScoreboard_GUIChampionshipScoreboard.cpp
// FUNCTION: 0x0072CC30
GUI::GUIChampionshipScoreboard::GUIChampionshipScoreboard(const GUIChampionshipScoreboard& other)
    : GUIScene(other), GUIChampionshipScoreboard_data(other.GUIChampionshipScoreboard_data)
{
}

// From src/GUI/0x0072CD40_GUI_GUIChampionshipScoreboard_Clone.cpp
// FUNCTION: 0x0072CD40
SmartData::SmartObject* GUI::GUIChampionshipScoreboard::Clone()
{
    return new GUIChampionshipScoreboard(*this);
}
