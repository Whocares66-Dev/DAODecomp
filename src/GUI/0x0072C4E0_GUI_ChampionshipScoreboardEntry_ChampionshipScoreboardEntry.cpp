#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad[(sizeof(T) == 1) ? 4 : 10];
    ~Attribute();
};

class SmartObject {
public:
    int pad4[22];
    ~SmartObject();
};
}

namespace GUI {
class ChampionshipScoreboardEntry : public SmartData::SmartObject {
public:
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field58;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field80;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field90;
public:
    ~ChampionshipScoreboardEntry();
};
}

// FUNCTION: 0x0072C4E0
GUI::ChampionshipScoreboardEntry::~ChampionshipScoreboardEntry()
{
}
