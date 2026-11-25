#include "GUIISOEntry.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#define DAO_ADOPT_STORE_TYPES
#include "SmartData/IAttribute.h"
#undef DAO_ADOPT_STORE_TYPES
#include "Messages/Observable.h"

namespace ECBase {
class ECString;
template<class K, class V, class P> class ECHashMap;
template<class K> class ECHashParams;
}





// FUNCTION: 0x0061B1F0
GUIISOEntry::~GUIISOEntry() {}
