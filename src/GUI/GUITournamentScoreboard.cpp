#include "GUI/GUITournamentScoreboard.h"
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "GUI/GUIScene.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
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

namespace GUI {
class TournamentScoreboardEntry;
}

namespace SmartData {
class AttrA {
public:
    virtual ~AttrA();
};
}

namespace SmartData {
class AttrB {
public:
    virtual ~AttrB();
    int unk4;
};
}

namespace SmartData {
class AttrBase : public AttrA, public AttrB {
public:
    virtual ~AttrBase();
};
}


// From src/GUI/0x0072C070_GUI_GUITournamentScoreboard_GUITournamentScoreboard_constGUI_GUITournamentScoreb.cpp
// FUNCTION: 0x0072C070
GUI::GUITournamentScoreboard::GUITournamentScoreboard(const GUITournamentScoreboard& other)
    : GUIScene(other), GUITournamentScoreboard_data(other.GUITournamentScoreboard_data)
{
}

// From src/GUI/0x0072C180_GUI_GUITournamentScoreboard_Clone.cpp
// FUNCTION: 0x0072C180
SmartData::SmartObject* GUI::GUITournamentScoreboard::Clone()
{
    return new GUITournamentScoreboard(*this);
}
