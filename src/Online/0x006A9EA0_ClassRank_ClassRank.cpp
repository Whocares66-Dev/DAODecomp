// Candidate for 0x006A9EA0 ClassRank::~ClassRank.

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    ~Attribute();
};

class SmartObject {
public:
    ~SmartObject();
    int pad[0x58 / 4];
};
}

class ClassRank : public SmartData::SmartObject {
public:
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
    ~ClassRank();
};

// FUNCTION: 0x006A9EA0
ClassRank::~ClassRank()
{
}
