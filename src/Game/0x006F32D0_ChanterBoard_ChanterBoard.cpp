// Candidate for 0x006F32D0 ChanterBoard::~ChanterBoard.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

template<class T> class ECDynArray { public: ~ECDynArray(); };
}
class TlkString { public: ~TlkString(); };
class ChanterEntry;

namespace SmartData {
struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class A, class B, class C, class D>
class Attribute {
public:
    ~Attribute();
    int unk0;
};

class SmartObject {
public:
    ~SmartObject();
    int pad[0x58 / 4];
};
}

class ChanterBoard : public SmartData::SmartObject {
public:
    ~ChanterBoard();
private:
    SmartData::Attribute<ECBase::ECDynArray<ChanterEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field58;
    int pad1[6];
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field74;
    int pad2[12];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldA8;
};

// FUNCTION: 0x006F32D0
ChanterBoard::~ChanterBoard()
{
}
