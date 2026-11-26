#include "GUI/GUIGeneralScoreboard.h"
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


// From src/GUI/0x0072D730_GUI_GUIGeneralScoreboard_GUIGeneralScoreboard.cpp
// FUNCTION: 0x0072D730
GUI::GUIGeneralScoreboard::GUIGeneralScoreboard(const GUIGeneralScoreboard& other)
    : GUIScene(other), GUIGeneralScoreboard_data(other.GUIGeneralScoreboard_data)
{
}

// From src/GUI/0x0072D970_GUI_GUIGeneralScoreboard_Clone.cpp
// FUNCTION: 0x0072D970
SmartData::SmartObject* GUI::GUIGeneralScoreboard::Clone()
{
    return new GUIGeneralScoreboard(*this);
}
