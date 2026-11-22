#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

class TlkString {
public:
    int pad[13];
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T> struct AttrSize { enum { value = 0x10 }; };
template<> struct AttrSize<ECBase::ECString> { enum { value = 0x28 }; };
template<> struct AttrSize<TlkString> { enum { value = 0x34 }; };

template<class T, class L, class S, class O>
class Attribute {
public:
    char pad0[AttrSize<T>::value];
    ~Attribute();
};

class SmartObject {
public:
    ~SmartObject();
    char pad0[0x58];
};
}

class PlotGroup : public SmartData::SmartObject {
public:
    ~PlotGroup();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> resRef;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> name;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> expandedInCurrentQuests;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> expandedInCompletedQuests;
    SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> priority;
};

// FUNCTION: 0x006EC710
PlotGroup::~PlotGroup()
{
}
