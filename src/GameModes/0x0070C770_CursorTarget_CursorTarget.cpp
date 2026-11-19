namespace std {
class wstring {
public:
    ~wstring();
};
}

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template <class T, class A, class B, class C>
class Attribute {
public:
    int unk0[4];
    ~Attribute();
};
}

class CursorTarget : public SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    int pad10[22];
    std::wstring unk68;
    ~CursorTarget();
};

// FUNCTION: 0x0070C770
CursorTarget::~CursorTarget() {
}
