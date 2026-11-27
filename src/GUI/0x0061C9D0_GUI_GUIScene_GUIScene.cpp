#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/ObserverNotification.h"
#undef GetClassInfo
#undef RegisterClass
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x0061C9D0 GUI::GUIScene::GUIScene (copy constructor).

#include "Messages/Observer.h"  // verified class header (tools/adopt.py)






// FUNCTION: 0x0061C9D0
GUI::GUIScene::GUIScene(const GUIScene& other)
    : SmartData::SmartObject(other), name(other.name), filename(other.filename),
      layer(other.layer), behaviourMask(other.behaviourMask), movieFlags(other.movieFlags),
      cached(other.cached), system(other.system), shown(other.shown), hiddenKept(other.hiddenKept),
      field_0xBE(other.field_0xBE), field_0xBF(other.field_0xBF)
{
}




