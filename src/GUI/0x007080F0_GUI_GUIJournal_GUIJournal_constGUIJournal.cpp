#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Candidate for 0x007080F0 GUI::GUIJournal::GUIJournal(const GUIJournal&).

#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"

#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"








namespace GUI {


class GUIJournal : public GUIScene {
public:
    GUIJournal(const GUIJournal& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual SmartData::SmartObject* Clone();
    virtual int RegisterClass();
    virtual ~GUIJournal();
    virtual void OnShow();
    virtual void Close();

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0c0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0e8;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a110;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a120;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a148;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a170;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a198;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1c0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1e8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a210;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a238;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a248;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a258;
};
}

// FUNCTION: 0x007080F0
GUI::GUIJournal::GUIJournal(const GUIJournal& other)
    : GUIScene(other), a0c0(other.a0c0), a0e8(other.a0e8), a110(other.a110), a120(other.a120),
      a148(other.a148), a170(other.a170), a198(other.a198), a1c0(other.a1c0), a1e8(other.a1e8),
      a210(other.a210), a238(other.a238), a248(other.a248), a258(other.a258)
{
}
