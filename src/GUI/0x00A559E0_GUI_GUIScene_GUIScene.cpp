#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Isolate incompatible support declarations in the verified message headers.
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
namespace std {
template<> basic_string<unsigned short>::~basic_string();
}






namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual SmartData::SmartObject* Clone();
    virtual int RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    std::basic_string<unsigned short> name;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> filename;
    int layer;
    unsigned int behaviourMask;
    unsigned int movieFlags;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cached;
    void* system;
    bool shown;
    bool hiddenKept;
};
}

// FUNCTION: 0x00A559E0
GUI::GUIScene::~GUIScene()
{
}


