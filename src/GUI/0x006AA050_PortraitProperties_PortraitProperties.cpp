namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int pad[20];
};

class SmartObject {
public:
    ~SmartObject();
    int pad[27];
};
}

class PortraitProperties : public SmartData::SmartObject {
public:
    ~PortraitProperties();
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_6C;
};

// FUNCTION: 0x006AA050
PortraitProperties::~PortraitProperties() {
}
