namespace ECBase {
struct ECString { int pad[10]; };
}

namespace SmartData {
template<class T, int N> class Attribute {
public:
    ~Attribute();
    int pad[N];
};

class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    int unk4;
};
}

namespace Messages {
class MessageObserver {
public:
    virtual void OnNotify(void* message) {}
    int pad[4];
};
}

class SaveVB1C {
public:
    virtual void Touch1C() {}
};

class SaveVB20 {
public:
    virtual void Touch20() {}
    int pad[15];
};

class SaveFileInfo : public SmartData::SmartObject, public Messages::MessageObserver, public SaveVB1C, public SaveVB20 {
public:
    virtual ~SaveFileInfo();
    SmartData::Attribute<int, 4> a60;
    SmartData::Attribute<int, 4> a70;
    SmartData::Attribute<ECBase::ECString, 10> a80;
    SmartData::Attribute<int, 4> aA8;
    SmartData::Attribute<ECBase::ECString, 10> aB8;
    SmartData::Attribute<ECBase::ECString, 10> aE0;
    SmartData::Attribute<ECBase::ECString, 10> a108;
    SmartData::Attribute<ECBase::ECString, 10> a130;
    SmartData::Attribute<ECBase::ECString, 10> a158;
};

// FUNCTION: 0x006CBB00
SaveFileInfo::~SaveFileInfo()
{
}
