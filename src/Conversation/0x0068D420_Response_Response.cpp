namespace ECBase { struct ECString { int v; }; }

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    int storage[10];
    ~Attribute();
};

class SmartObject {
public:
    int base[0x58 / 4];
    ~SmartObject();
};
}

class Response : public SmartData::SmartObject {
public:
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrStr;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrInt;
    ~Response();
};

// FUNCTION: 0x0068D420
Response::~Response()
{
}
