// Candidate for 0x007B6FD0 GUI::GUIPaperdoll::CharData::~CharData

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

template<class T> class ECDynArray {};
}

namespace SmartData {
struct NoMemberLookup {};
struct IndexedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int data;
};

class SmartObject {
public:
    ~SmartObject();
    int data;
};
}

namespace GUI {
namespace GUIPaperdoll {
class CharData : public SmartData::SmartObject {
public:
    typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrStr;
    typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrIntArr;
    typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrUIntArr;
    typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrFloatArr;
    typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;
    typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrUChar;

    int pad0[(0x58 - 4) / 4];
    AttrUChar a58;
    int pad58[3];
    AttrInt a68;
    int pad68[3];
    AttrInt a78;
    int pad78[3];
    AttrInt a88;
    int pad88[3];
    AttrStr a98;
    int pad98[9];
    AttrUIntArr aC0;
    int padC0[6];
    AttrIntArr aDC;
    int padDC[6];
    AttrIntArr aF8;
    int padF8[6];
    AttrFloatArr a114;
    int pad114[6];
    AttrStr a130;

    ~CharData();
};
}
}

// FUNCTION: 0x007B6FD0
GUI::GUIPaperdoll::CharData::~CharData()
{
}
