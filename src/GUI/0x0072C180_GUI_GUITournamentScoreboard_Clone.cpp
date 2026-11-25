#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "GUI/GUIScene.h"
#include "GUI/GUITournamentScoreboard.h"
namespace ECBase { template<class T> class ECDynArray; }
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"

#include "Messages/Observer.h"

namespace GUI {
class TournamentScoreboardEntry;
}



namespace SmartData {
class AttrA {
public:
    virtual ~AttrA();
};

class AttrB {
public:
    virtual ~AttrB();
    int unk4;
};

class AttrBase : public AttrA, public AttrB {
public:
    virtual ~AttrBase();
};

}



// FUNCTION: 0x0072C180
SmartData::SmartObject* GUI::GUITournamentScoreboard::Clone()
{
    return new GUITournamentScoreboard(*this);
}
