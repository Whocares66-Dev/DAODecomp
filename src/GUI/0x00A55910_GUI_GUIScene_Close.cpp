#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
// Candidate for 0x00A55910 GUI::GUIScene::Close.

#include "Messages/Observer.h"  // verified class header (tools/adopt.py)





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
    std::wstring name;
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

extern void* g_graphics;

struct ClientExoApp {
    char pad[0x158];
    void* guiSystem;
};
extern ClientExoApp* g_clientExoApp;

// FUNCTION: 0x00A55910
void GUI::GUIScene::Close()
{
    if (name.size() != 0) {
        if ((behaviourMask & 1) != 0) {
            void** gvt = *(void***)g_graphics;
            ((void (__thiscall*)(void*, int))gvt[0x98 / 4])(g_graphics, 1);
        }
        if ((behaviourMask & 4) != 0) {
            void** svt = *(void***)system;
            ((void (__thiscall*)(void*, std::wstring*))svt[0x144 / 4])(system, &name);
        }
        else {
            void** svt = *(void***)system;
            ((void (__thiscall*)(void*, std::wstring*))svt[0x48 / 4])(system, &name);
        }
        shown = false;
        hiddenKept = false;
        if ((behaviourMask & 8) != 0) {
            ClientExoApp* app = g_clientExoApp;
            void* gs = app->guiSystem;
            void** vt = *(void***)gs;
            ((void (__thiscall*)(void*, int))vt[0x64 / 4])(gs, 0);
        }
    }
}
