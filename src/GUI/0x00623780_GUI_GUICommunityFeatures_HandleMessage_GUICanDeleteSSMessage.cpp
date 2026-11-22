#include "SmartData/IAttribute.h"
#include "GUICanDeleteSSMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

// ECFileAccess uses this name independently of the Windows API macro.
#undef DeleteFile

// Use the message base from GUICanDeleteSSMessage.h; the dialog header
// independently declares that base with an incompatible InitType return type.
namespace GUI {
class DialogBoxClosedMessage : public Messages::Message {
public:
    DialogBoxClosedMessage(const DialogBoxClosedMessage& other) : Messages::Message(other) {}
    DialogBoxClosedMessage() : Messages::Message() {}
    virtual void Read_UInt(void* stream) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* CreateDefault();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;

    __forceinline const T& operator[](unsigned index) const {
        if (index < this->size())
            return std::vector<T>::operator[](index);
        return s_default;
    }
};
}

namespace SmartData {
template<class T> class IndexedPointerMemberLookup;
template<class T> class NoMemberLookup;
template<class T> class InternalStorage;
class ObserverNotification;

template<class T, template<class> class Lookup, template<class> class Storage, class Notification>
class Attribute {
public:
    int unk0[3];
    T value;
    __declspec(noinline) const T* GetAddress() const { return &value; }
    T GetValue() const;
};
}

namespace Messages {
bool Send(void* message, void* receiver);
}

class IGUISystem;
class CClientExoApp {
public:
    char pad0[0x158];
    IGUISystem* guiSystem;
};
extern CClientExoApp* g_clientExoApp;

class ECFileAccess {
public:
    static bool DeleteFile(const ECBase::ECString* path);
};

namespace GUI {
class GUIScreenshotInfo {
public:
    char pad0[0x58];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    char pad80[0x1b8 - 0x80];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1b8;
};

class GUICommunityFeatures {
public:
    char pad0[0x128];
    SmartData::Attribute<ECBase::ECDynArray<GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr128;

    bool HandleMessage_GUICanDeleteSSMessage(const GUICanDeleteSSMessage& message);
};
}

// FUNCTION: 0x00623780
bool GUI::GUICommunityFeatures::HandleMessage_GUICanDeleteSSMessage(const GUICanDeleteSSMessage& message)
{
    IGUISystem* system = g_clientExoApp->guiSystem;
    if (system) {
        DialogBoxClosedMessage closed;
        Messages::Send(&closed, system);
    }
    if (message.flag4 == 1) {
        
        for (unsigned i = 0; i < attr128.GetAddress()->size(); ++i) {
            GUIScreenshotInfo* info = (*attr128.GetAddress())[i];
            if (info && info->attr1b8.GetValue() == true)
                ECFileAccess::DeleteFile(info->attr58.GetAddress());
        }
        // The SmartObject's IAttribute base is at +0x1c.
        reinterpret_cast<SmartData::IAttribute*>(pad0 + 0x1c)->RefreshData();
    }
    return true;
}
