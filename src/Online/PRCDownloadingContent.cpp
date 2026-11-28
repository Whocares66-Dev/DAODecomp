#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "PRCContent.h"
#include "PRCDownloadingContent.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
// This vftable uses the named base implementations. Consume the header's
// pure initializers as static constants, retaining the actual virtual methods.
#define HasMember(args)                                                                                                \
    HasMember(args);                                                                                                   \
    static const int HasMemberPureMarker
#define GetMemberId(args)                                                                                              \
    GetMemberId(args);                                                                                                 \
    static const int GetMemberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"

// These verified snapshots describe overlapping dependencies differently.
// Keep each snapshot intact in a separate scope.
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"

// FUNCTION: 0x004AA6E0
PRCDownloadingContent::~PRCDownloadingContent()
{
}
