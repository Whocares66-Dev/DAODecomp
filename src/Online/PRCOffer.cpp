#include "PRCOffer.h"
#include "SmartData/IAttribute.h"     // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "PRCContent.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

typedef char ReceiverSizesMatch[sizeof(Messages::MessageReceiver) ==
                                        sizeof(Messages::MessageReceiver)
                                    ? 1
                                    : -1];

namespace ECBase {
class ECString;
}

namespace SmartData {
class AttrBase2 {
public:
  virtual ~AttrBase2();
};
} // namespace SmartData

// From src/Online/0x004AC250_PRCOffer_PRCOffer.cpp
// FUNCTION: 0x004AC250
PRCOffer::~PRCOffer() {}
