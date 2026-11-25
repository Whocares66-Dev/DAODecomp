#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "GUI/GUIScene.h"
#include "GUI/GUIStartMenu.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
namespace ECBase {  }


namespace SmartData {
class AttrBase {
public:
    virtual ~AttrBase();
};
class HashBase {
public:
    virtual ~HashBase();
    int unk4;
};
}



// FUNCTION: 0x0072E880
SmartData::SmartObject* GUI::GUIStartMenu::Clone()
{
    return new GUIStartMenu(*this);
}
