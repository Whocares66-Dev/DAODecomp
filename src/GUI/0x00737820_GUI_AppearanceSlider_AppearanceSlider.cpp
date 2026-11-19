namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class CustomStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int pad[4];
};

class SmartObject {
public:
    ~SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    int pad[1];
};
}

namespace Messages {
class MessageObserver {
public:
    virtual void OnNotify() {}
    int pad[1];
};
}

class TlkString {};

namespace GUI {
class AppearanceSliderBase8 : public Messages::MessageObserver {
public:
    int pad[3];
};
class AppearanceSliderBase1c {
public:
    virtual void Unk1c() {}
};
class AppearanceSliderBase20 {
public:
    virtual void Unk20() {}
    int pad[13];
};

template <class T>
class AppearanceSlider {};

template <>
class AppearanceSlider<float> : public SmartData::SmartObject, public AppearanceSliderBase8, public AppearanceSliderBase1c, public AppearanceSliderBase20 {
public:
    virtual ~AppearanceSlider();
    SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
    int pad78[9];
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification> attr9c;
    int padac;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrb0;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrc0;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrd0;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attre0;
};
}

// FUNCTION: 0x00737820
GUI::AppearanceSlider<float>::~AppearanceSlider()
{
}
