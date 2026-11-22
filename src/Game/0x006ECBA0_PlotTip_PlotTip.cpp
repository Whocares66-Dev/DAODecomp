// Candidate for 0x006ECBA0 PlotTip::~PlotTip.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

namespace SmartData {
struct NoMemberLookup {};
struct ObjectIDMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad[4];
    ~Attribute();
};

class SmartObject {
public:
    ~SmartObject();
    int pad[0x58 / 4];
};
}

class PlotTip : public SmartData::SmartObject {
public:
    ~PlotTip();
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> object;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> tooltip;
    int gap78[6];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> activeQuest;
};

// FUNCTION: 0x006ECBA0
PlotTip::~PlotTip()
{
}
